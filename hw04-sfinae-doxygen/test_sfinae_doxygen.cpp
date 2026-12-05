#include <gtest/gtest.h>

#include <cstdint>
#include <list>
#include <string>
#include <tuple>
#include <vector>

#include "print_ip.h"

namespace {

template <typename T>
std::string Printed(const T& ip) {
    testing::internal::CaptureStdout();
    print_ip(ip);
    return testing::internal::GetCapturedStdout();
}

}  // namespace

TEST(PrintIp, IntegerPrintsAllBytesMostSignificantFirst) {
    EXPECT_EQ(Printed(int32_t{1}), "0.0.0.1\n");
}

TEST(PrintIp, IntegerPrintsBytesAsUnsigned) { EXPECT_EQ(Printed(int16_t{-2}), "255.254\n"); }

TEST(PrintIp, StringIsPrintedAsIs) { EXPECT_EQ(Printed(std::string{"not.an.ip"}), "not.an.ip\n"); }

TEST(PrintIp, VectorElementsArePrintedAsIs) {
    EXPECT_EQ(Printed(std::vector<int>{256, -1}), "256.-1\n");
}

TEST(PrintIp, ListElementsArePrintedAsIs) {
    EXPECT_EQ(Printed(std::list<std::string>{"a", "b"}), "a.b\n");
}

TEST(PrintIp, TupleElementsArePrintedAsIs) {
    EXPECT_EQ(Printed(std::make_tuple(256, -1)), "256.-1\n");
}
