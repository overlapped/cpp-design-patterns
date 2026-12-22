#pragma once
#include <algorithm>
#include <cstddef>
#include <vector>

// Идиома Erase-Remove: std::remove / std::remove_if НЕ удаляют элементы,
// а лишь сдвигают «оставляемые» в начало и возвращают итератор на новый
// логический конец. Чтобы действительно удалить, нужно вызвать erase
// на диапазоне [new_end, container.end()).
//
// Здесь — обёртки, чтобы не забывать про erase.

template <typename T, typename Alloc>
void erase_value(std::vector<T, Alloc>& v, const T& value) {
    v.erase(std::remove(v.begin(), v.end(), value), v.end());
}

template <typename Container, typename Pred>
void erase_if(Container& c, Pred pred) {
    c.erase(std::remove_if(c.begin(), c.end(), pred), c.end());
}