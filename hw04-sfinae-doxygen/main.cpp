#include <cstddef>
#include <cstdint>
#include <iostream>
#include <list>
#include <string>
#include <tuple>
#include <type_traits>
#include <vector>

// recursive print bytes helper function
template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
void print_bytes(const T& value, std::size_t bytes_left) {
    if (bytes_left > 1) {
        print_bytes(value >> 8, bytes_left - 1);
        std::cout << ".";
    }
    std::cout << (value & 0xFF);
}

// integral
template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
void print_ip(const T& ip) {
    print_bytes(ip, sizeof(T));
    std::cout << "\n";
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

// recursive print tuple helper function
template <std::size_t I = 0, typename T>
void print_tuple(const T& ip) {
    if constexpr (I < std::tuple_size_v<T>) {
        static_assert(std::is_same_v<std::tuple_element_t<0, T>, std::tuple_element_t<I, T>>,
                      "all tuple elements must have the same type");
        std::cout << (I == 0 ? "" : ".") << std::get<I>(ip);
        print_tuple<I + 1>(ip);
    }
}

// tuple
template <typename T>
struct is_tuple : std::false_type {};

template <typename... Ts>
struct is_tuple<std::tuple<Ts...>> : std::true_type {};

template <typename T, std::enable_if_t<is_tuple<T>::value, int> = 0>
void print_ip(const T& ip) {
    print_tuple(ip);
    std::cout << '\n';
}

int main() {
    print_ip(int8_t{-1});                            // 255
    print_ip(int16_t{0});                            // 0.0
    print_ip(int32_t{2130706433});                   // 127.0.0.1
    print_ip(int64_t{8875824491850138409});          // 123.45.67.89.101.112.131.41
    print_ip(std::string{"Hello, World!"});          // Hello, World!
    print_ip(std::vector<int>{100, 200, 300, 400});  // 100.200.300.400
    print_ip(std::list<short>{400, 300, 200, 100});  // 400.300.200.100
    print_ip(std::make_tuple(123, 456, 789, 0));     // 123.456.789.0
    return 0;
}
