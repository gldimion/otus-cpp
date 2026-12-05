/// @file
/// Printing of a conditional IP address given as an integer, a string, a container or a tuple.

#pragma once

#include <cstddef>
#include <iostream>
#include <list>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

/// Prints a conditional IP address: elements separated by dots, then a newline.
/// The overload is selected by SFINAE:
/// - integral type: all bytes as unsigned numbers, most significant first;
/// - std::string: as is;
/// - std::vector or std::list: elements as is;
/// - std::tuple: elements as is; elements of different types do not compile.
template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
void print_ip(const T& ip) {
    auto value = static_cast<std::make_unsigned_t<T>>(ip);
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        if (i > 0) {
            std::cout << '.';
        }
        std::size_t shift = 8 * (sizeof(T) - 1 - i);
        std::cout << ((value >> shift) & 0xFF);
    }
    std::cout << '\n';
}

// string
template <typename T, std::enable_if_t<std::is_same_v<T, std::string>, int> = 0>
void print_ip(const T& ip) {
    std::cout << ip << "\n";
}

// vector or list
template <typename T, std::enable_if_t<std::is_same_v<T, std::vector<typename T::value_type>> ||
                                           std::is_same_v<T, std::list<typename T::value_type>>,
                                       int> = 0>
void print_ip(const T& ip) {
    for (auto it = ip.begin(); it != ip.end(); ++it) {
        std::cout << (it == ip.begin() ? "" : ".") << *it;
    }
    std::cout << "\n";
}

/// Recursively prints tuple elements from index I separated by dots; element types must match.
template <std::size_t I = 0, typename T>
void print_tuple(const T& ip) {
    if constexpr (I < std::tuple_size_v<T>) {
        static_assert(std::is_same_v<std::tuple_element_t<0, T>, std::tuple_element_t<I, T>>,
                      "all tuple elements must have the same type");
        std::cout << (I == 0 ? "" : ".") << std::get<I>(ip);
        print_tuple<I + 1>(ip);
    }
}

/// Trait used by SFINAE to select the tuple overload of print_ip.
template <typename T>
struct is_tuple : std::false_type {};

template <typename... Ts>
struct is_tuple<std::tuple<Ts...>> : std::true_type {};

// tuple
template <typename T, std::enable_if_t<is_tuple<T>::value, int> = 0>
void print_ip(const T& ip) {
    print_tuple(ip);
    std::cout << '\n';
}
