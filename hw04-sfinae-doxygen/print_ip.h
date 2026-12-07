/// @file
/// @brief Printing of a conditional IP address with variants selected by SFINAE.

#pragma once

#include <cstddef>
#include <iostream>
#include <list>
#include <ostream>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

/// @brief Prints all bytes of an integral value from the most significant, as unsigned numbers.
/// @tparam T Integral type of any size.
/// @param ip Integer representing the IP address.
/// @param os Output stream, std::cout by default.
template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
void print_ip(const T& ip, std::ostream& os = std::cout) {
    auto value = static_cast<std::make_unsigned_t<T>>(ip);
    for (std::size_t i = 0; i < sizeof(T); ++i) {
        if (i > 0) {
            os << '.';
        }
        std::size_t shift = 8 * (sizeof(T) - 1 - i);
        os << ((value >> shift) & 0xFF);
    }
    os << '\n';
}

/// @brief Prints a string as is.
/// @tparam T std::string.
/// @param ip String representing the IP address.
/// @param os Output stream, std::cout by default.
template <typename T, std::enable_if_t<std::is_same_v<T, std::string>, int> = 0>
void print_ip(const T& ip, std::ostream& os = std::cout) {
    os << ip << '\n';
}

/// @brief Trait used by SFINAE to select the container overload of print_ip.
/// @tparam T Type to check, true for std::vector and std::list.
template <typename T>
struct is_container : std::false_type {};

template <typename T, typename Alloc>
struct is_container<std::vector<T, Alloc>> : std::true_type {};

template <typename T, typename Alloc>
struct is_container<std::list<T, Alloc>> : std::true_type {};

/// @brief Prints elements of std::vector or std::list as is, separated by dots.
/// @tparam T Container type, std::vector or std::list.
/// @param ip Container representing the IP address.
/// @param os Output stream, std::cout by default.
template <typename T, std::enable_if_t<is_container<T>::value, int> = 0>
void print_ip(const T& ip, std::ostream& os = std::cout) {
    for (auto it = ip.begin(); it != ip.end(); ++it) {
        os << (it == ip.begin() ? "" : ".") << *it;
    }
    os << '\n';
}

/// @brief Recursively prints tuple elements from index I, separated by dots.
/// @tparam I Index of the first element to print.
/// @tparam T std::tuple type, all element types must match.
/// @param ip Tuple representing the IP address.
/// @param os Output stream.
template <std::size_t I = 0, typename T>
void print_tuple(const T& ip, std::ostream& os) {
    if constexpr (I < std::tuple_size_v<T>) {
        static_assert(std::is_same_v<std::tuple_element_t<0, T>, std::tuple_element_t<I, T>>,
                      "all tuple elements must have the same type");
        os << (I == 0 ? "" : ".") << std::get<I>(ip);
        print_tuple<I + 1>(ip, os);
    }
}

/// @brief Trait used by SFINAE to select the tuple overload of print_ip.
/// @tparam T Type to check, true for std::tuple.
template <typename T>
struct is_tuple : std::false_type {};

template <typename... Ts>
struct is_tuple<std::tuple<Ts...>> : std::true_type {};

/// @brief Prints elements of std::tuple as is, separated by dots, element types must match.
/// @tparam T std::tuple type with elements of the same type.
/// @param ip Tuple representing the IP address.
/// @param os Output stream, std::cout by default.
template <typename T, std::enable_if_t<is_tuple<T>::value, int> = 0>
void print_ip(const T& ip, std::ostream& os = std::cout) {
    print_tuple(ip, os);
    os << '\n';
}
