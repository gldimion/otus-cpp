#include <iostream>
#include <map>

#include "allocator.h"
#include "container.h"

constexpr int factorial(int n) noexcept {
    if (n < 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    std::map<int, int> m1;
    std::map<int, int, std::less<>, MyAllocator<std::pair<const int, int>, 10>> m2;
    for (int i = 0; i < 10; ++i) {
        m1.emplace(i, factorial(i));
        m2.emplace(i, factorial(i));
    }

    for (const auto& [key, value] : m2) {
        std::cout << key << ' ' << value << '\n';
    }

    MyList<int> l1;
    MyList<int, MyAllocator<int, 10>> l2;
    for (int i = 0; i < 10; ++i) {
        l1.push_back(i);
        l2.push_back(i);
    }

    for (int value : l2) {
        std::cout << value << '\n';
    }

    return 0;
}
