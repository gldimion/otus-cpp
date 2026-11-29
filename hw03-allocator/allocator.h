#pragma once

#include <cstdlib>
#include <new>

template <typename T, std::size_t N>
struct MyAllocator {
    using value_type = T;

    template <typename U>
    struct rebind {
        using other = MyAllocator<U, N>;
    };

    MyAllocator() = default;

    template <typename U>
    explicit MyAllocator(const MyAllocator<U, N>& /*other*/) {}

    T* allocate(std::size_t n) {
        auto* p = std::malloc(n * sizeof(T));
        if (p == nullptr) {
            throw std::bad_alloc();
        }
        return reinterpret_cast<T*>(p);
    }

    void deallocate(T* p, std::size_t /*n*/) { std::free(p); }
};

template <typename T, typename U, std::size_t N>
constexpr bool operator==(const MyAllocator<T, N>& /*lhs*/,
                          const MyAllocator<U, N>& /*rhs*/) noexcept {
    return false;
}

template <typename T, typename U, std::size_t N>
constexpr bool operator!=(const MyAllocator<T, N>& /*lhs*/,
                          const MyAllocator<U, N>& /*rhs*/) noexcept {
    return true;
}
