#pragma once
#include <iterator>

template<typename It, typename Compare>
void insertion_sort(It first, It last, Compare comp) {
    for (It i = first + 1; i < last; ++i) {
        auto key = std::move(*i);
        It j = i;
        while (j > first && comp(key, *(j - 1))) {
            *j = std::move(*(j - 1));
            --j;
        }
        *j = std::move(key);
    }
}
