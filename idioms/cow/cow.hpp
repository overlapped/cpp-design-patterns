#pragma once
#include <memory>
#include <string>
#include <vector>
#include <cstddef>

// COW (Copy-on-Write): данные разделяются между копиями через
// shared_ptr, но при записи копия делает свою копию (detach).
// Копирование дешёвое (только shared_ptr), запись — дорогая
// (копия данных), но только если данные реально разделены.
//
// Классический пример — std::string в старых реализациях (до C++11),
// но там COW убрали из-за проблем с многопоточностью. Здесь COW
// показан как идиома для value-типа с дорогими данными.

class CowString {
public:
    CowString() : data_(std::make_shared<std::string>()) {}
    explicit CowString(std::string s)
        : data_(std::make_shared<std::string>(std::move(s))) {}

    // Копирование дешёвое: shared_ptr инкрементит refcount
    CowString(const CowString&) = default;
    CowString& operator=(const CowString&) = default;
    CowString(CowString&&) noexcept = default;
    CowString& operator=(CowString&&) noexcept = default;
    ~CowString() = default;

    // Read-only: не detach'ит
    std::size_t size() const { return data_->size(); }
    const std::string& str() const { return *data_; }
    char operator[](std::size_t i) const { return (*data_)[i]; }

    // Запись: detach, если данные разделены
    void append(const std::string& suffix) {
        detach();
        data_->append(suffix);
    }

    void set(std::size_t i, char c) {
        detach();
        (*data_)[i] = c;
    }

    // Для тестов: разделены ли данные с другой копией
    bool isShared() const { return data_.use_count() > 1; }

private:
    void detach() {
        if (data_.use_count() > 1) {
            data_ = std::make_shared<std::string>(*data_);
        }
    }

    std::shared_ptr<std::string> data_;
};