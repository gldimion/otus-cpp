#include <gtest/gtest.h>

#include <cstdint>
#include <map>
#include <new>
#include <numeric>
#include <utility>
#include <vector>

#include "allocator.h"
#include "container.h"

TEST(MyAllocator, AllocatesChunkContiguously) {
    MyAllocator<std::uint64_t, 3> alloc;
    std::uint64_t* first = alloc.allocate(1);

    EXPECT_EQ(alloc.allocate(1), first + 1);
    EXPECT_EQ(alloc.allocate(1), first + 2);
}

TEST(MyAllocator, ThrowsWhenRequestExceedsChunk) {
    MyAllocator<int, 3> alloc;

    EXPECT_THROW(alloc.allocate(4), std::bad_alloc);
}

TEST(MyAllocator, ExpandsWhenChunkIsFull) {
    MyAllocator<int, 2> alloc;
    alloc.allocate(2);

    EXPECT_NO_THROW(alloc.allocate(1));
}

TEST(MyAllocator, ReusesFreedSlot) {
    MyAllocator<int, 3> alloc;
    int* p = alloc.allocate(1);
    alloc.deallocate(p, 1);

    EXPECT_EQ(alloc.allocate(1), p);
}

TEST(MyAllocator, ReusesFreedMultiElementBlock) {
    MyAllocator<int, 3> alloc;
    int* p = alloc.allocate(3);
    alloc.deallocate(p, 3);

    EXPECT_EQ(alloc.allocate(3), p);
}

TEST(MyAllocator, ReusesFreedBlocksForSmallerRequest) {
    MyAllocator<int, 3> alloc;
    int* p = alloc.allocate(3);
    alloc.deallocate(p, 3);

    EXPECT_EQ(alloc.allocate(2), p);
}

TEST(MyAllocator, SharesMemoryWithRebound) {
    MyAllocator<int, 3> alloc;
    MyAllocator<std::int64_t, 3> rebound(alloc);
    MyAllocator<int, 3> rebound_back(rebound);
    int* p = rebound_back.allocate(1);
    alloc.deallocate(p, 1);

    EXPECT_TRUE(alloc == rebound);
    EXPECT_EQ(alloc.allocate(1), p);
}

TEST(MyAllocator, MovedFromMapStaysUsable) {
    using Map = std::map<int, int, std::less<>, MyAllocator<std::pair<const int, int>, 10>>;
    Map source;
    source.emplace(1, 1);

    Map target = std::move(source);
    source.emplace(2, 2);  // NOLINT(bugprone-use-after-move): moved-from map is reused on purpose

    EXPECT_EQ(source.size(), 1U);
    EXPECT_EQ(target.size(), 1U);
}

TEST(MyList, KeepsInsertionOrderAcrossChunks) {
    MyList<int, MyAllocator<int, 3>> list;
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }

    EXPECT_EQ(std::vector<int>(list.begin(), list.end()),
              (std::vector<int>{0, 1, 2, 3, 4, 5, 6, 7, 8, 9}));
}

TEST(MyList, TracksSize) {
    MyList<int> list;
    EXPECT_TRUE(list.empty());

    list.push_back(1);
    list.push_back(2);

    EXPECT_FALSE(list.empty());
    EXPECT_EQ(list.size(), 2U);
}

TEST(MyList, IteratesThroughConstReference) {
    MyList<int, MyAllocator<int, 3>> list;
    for (int i = 1; i <= 4; ++i) {
        list.push_back(i);
    }
    const auto& const_list = list;

    EXPECT_EQ(std::accumulate(const_list.begin(), const_list.end(), 0), 10);
}
