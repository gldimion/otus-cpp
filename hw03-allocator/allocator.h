#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <new>

template <typename T, std::size_t N>
class MyAllocator {
public:
    using value_type = T;

    template <typename U>
    struct rebind {
        using other = MyAllocator<U, N>;
    };

    MyAllocator() : pool_(std::make_shared<Pool>()) {}

    template <typename U>
    explicit MyAllocator(const MyAllocator<U, N>& /*other*/) : MyAllocator() {}

    MyAllocator(const MyAllocator&) noexcept = default;
    MyAllocator& operator=(const MyAllocator&) noexcept = default;

    T* allocate(std::size_t n) {
        static_assert(alignof(T) <= alignof(std::max_align_t),
                      "over-aligned types are not supported");
        Pool& pool = *pool_;
        if (n == 1 && pool.free != nullptr) {  // reuse a freed block
            FreeBlock* block = pool.free;
            pool.free = block->next;
            return reinterpret_cast<T*>(block);
        }
        if (n > N) {
            throw std::bad_alloc();
        }
        if (pool.last == nullptr || pool.last->used + n > N) {
            pool.AddChunk();
        }
        // take the next unused blocks of the last chunk
        std::byte* p = pool.last->data + pool.last->used * BlockSize();
        pool.last->used += n;
        return reinterpret_cast<T*>(p);
    }

    void deallocate(T* p, std::size_t n) noexcept {
        auto* bytes = reinterpret_cast<std::byte*>(p);
        for (std::size_t i = 0; i < n; ++i) {  // the freed block becomes the head of the free list
            pool_->free = new (bytes + i * BlockSize()) FreeBlock{pool_->free};
        }
    }

    friend bool operator==(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return lhs.pool_ == rhs.pool_;
    }

    friend bool operator!=(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return !(lhs == rhs);
    }

private:
    // freed block stores the link to the next free block instead of the element
    struct FreeBlock {
        FreeBlock* next;
    };

    // each block must fit and be aligned for both T and FreeBlock
    static constexpr std::size_t BlockSize() {
        std::size_t align = std::max(alignof(T), alignof(FreeBlock));
        std::size_t size = std::max(sizeof(T), sizeof(FreeBlock));
        return (size + align - 1) / align * align;
    }

    // N blocks allocated at once, used = how many are taken
    struct Chunk {
        std::byte* data;
        std::size_t used;
        Chunk* prev;
    };

    // all chunks and the free list, shared by allocator copies
    struct Pool {
        Pool() = default;
        Pool(const Pool&) = delete;
        Pool& operator=(const Pool&) = delete;

        ~Pool() {
            while (last != nullptr) {
                Chunk* prev = last->prev;
                std::free(last->data);
                delete last;
                last = prev;
            }
        }

        void AddChunk() {
            auto* chunk = new Chunk{nullptr, 0, last};
            chunk->data = static_cast<std::byte*>(std::malloc(N * BlockSize()));
            if (chunk->data == nullptr) {
                delete chunk;
                throw std::bad_alloc();
            }
            last = chunk;
        }

        Chunk* last = nullptr;
        FreeBlock* free = nullptr;
    };

    std::shared_ptr<Pool> pool_;
};
