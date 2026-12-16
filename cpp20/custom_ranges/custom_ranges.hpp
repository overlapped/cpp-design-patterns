#pragma once
#include <ranges>
#include <concepts>
#include <iterator>
#include <cstddef>
#include <utility>

namespace custom {

template<std::ranges::input_range R>
class stride_view : public std::ranges::view_interface<stride_view<R>> {
public:
    stride_view() = default;
    stride_view(R base, std::size_t n)
        : base_(std::move(base)), n_(n == 0 ? 1 : n) {}

    struct iterator {
        using base_iterator = std::ranges::iterator_t<R>;
        using difference_type = std::ranges::range_difference_t<R>;
        using value_type = std::ranges::range_value_t<R>;
        using reference = std::ranges::range_reference_t<R>;
        using iterator_concept = std::input_iterator_tag;

        base_iterator current{};
        base_iterator end{};
        difference_type stride = 1;

        reference operator*() const { return *current; }

        iterator& operator++() {
            for (difference_type i = 0; i < stride; ++i) {
                if (current == end) break;
                ++current;
            }
            return *this;
        }

        void operator++(int) { ++(*this); }

        bool operator==(const iterator& other) const {
            return current == other.current;
        }
    };

    iterator begin() {
        return iterator{std::ranges::begin(base_),
                        std::ranges::end(base_), n_};
    }

    iterator end() {
        return iterator{std::ranges::end(base_),
                        std::ranges::end(base_), n_};
    }

    std::size_t size() requires std::ranges::sized_range<R> {
        auto total = std::ranges::size(base_);
        return (total + n_ - 1) / n_;
    }

private:
    R base_{};
    std::size_t n_ = 1;
};

// Фабрика без |: stride(r, n)
template<std::ranges::input_range R>
auto stride(R&& r, std::size_t n) {
    return stride_view<std::ranges::views::all_t<R>>(
        std::ranges::views::all(std::forward<R>(r)), n);
}

// Deduction guide: позволяет писать stride_view(v, n) без указания
// типа. Выводит stride_view<views::all_t<R>> — то есть view, а не
// контейнер, чтобы не копировать данные.
template<std::ranges::input_range R>
stride_view(R&&, std::size_t) -> stride_view<std::ranges::views::all_t<R>>;

} // namespace custom
