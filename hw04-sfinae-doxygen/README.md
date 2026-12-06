# print_ip

Prints a conditional IP address: its elements separated by dots.
The variant of `print_ip` is selected by SFINAE depending on the argument type:

- integral type: all bytes from the most significant, as unsigned numbers, `int32_t{2130706433}` gives `127.0.0.1`
- `std::string`: as is
- `std::vector` or `std::list`: elements as is, `{100, 200, 300, 400}` gives `100.200.300.400`
- `std::tuple` of elements of the same type: elements as is, different types do not compile

The implementation is in print_ip.h.
