#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <memory>
#include <new>

namespace allocator_internal {

// blocks of one size, taken from chunks of blocks_per_chunk blocks
class Pool {
public:
    Pool(std::size_t block_size, std::size_t blocks_per_chunk)
        : block_size_(block_size), blocks_per_chunk_(blocks_per_chunk) {}

    Pool(const Pool&) = delete;
    Pool& operator=(const Pool&) = delete;

    ~Pool() {
        while (last_ != nullptr) {
            Chunk* prev = last_->prev;
            std::free(last_->data);
            delete last_;
            last_ = prev;
        }
    }

    void* Allocate(std::size_t n) {
        if (n == 0) {
            return nullptr;
        }
        if (n == 1 && free_ != nullptr) {  // reuse a freed block
            FreeBlock* block = free_;
            free_ = block->next;
            return block;
        }
        if (n > blocks_per_chunk_) {
            throw std::bad_alloc();
        }
        if (void* p = TakeFreeRange(n)) {  // reuse a freed range
            return p;
        }
        if (last_ == nullptr || last_->used + n > blocks_per_chunk_) {
            AddChunk();
        }
        // take the next unused blocks of the last chunk
        std::byte* p = last_->data + last_->used * block_size_;
        last_->used += n;
        return p;
    }

    void Deallocate(void* p, std::size_t n) noexcept {
        if (n == 0) {
            return;
        }
        // the freed blocks become the head of a free list
        if (n == 1) {
            free_ = new (p) FreeBlock{free_};
        } else {
            free_ranges_ = new (p) FreeRange{free_ranges_, n};
        }
    }

private:
    // freed block stores the link to the next free block instead of the element
    struct FreeBlock {
        FreeBlock* next;
    };

    // 2+ freed blocks in a row store the link and their count, one block may be too small for both
    struct FreeRange {
        FreeRange* next;
        std::size_t length;
    };

    // blocks_per_chunk blocks allocated at once, used = how many are taken
    struct Chunk {
        std::byte* data;
        std::size_t used;
        Chunk* prev;
    };

    // takes the first free range of at least n blocks, the rest of it stays free
    void* TakeFreeRange(std::size_t n) {
        for (FreeRange** link = &free_ranges_; *link != nullptr; link = &(*link)->next) {
            FreeRange* range = *link;
            if (range->length >= n) {
                *link = range->next;
                std::size_t rest = range->length - n;
                auto* p = reinterpret_cast<std::byte*>(range);
                if (rest > 0) {
                    Deallocate(p + n * block_size_, rest);
                }
                return p;
            }
        }
        return nullptr;
    }

    void AddChunk() {
        if (last_ != nullptr && last_->used < blocks_per_chunk_) {  // free the old chunk's rest
            Deallocate(last_->data + last_->used * block_size_, blocks_per_chunk_ - last_->used);
            last_->used = blocks_per_chunk_;
        }
        auto* chunk = new Chunk{nullptr, 0, last_};
        chunk->data = static_cast<std::byte*>(std::malloc(blocks_per_chunk_ * block_size_));
        if (chunk->data == nullptr) {
            delete chunk;
            throw std::bad_alloc();
        }
        last_ = chunk;
    }

    std::size_t block_size_;
    std::size_t blocks_per_chunk_;
    Chunk* last_ = nullptr;
    FreeBlock* free_ = nullptr;
    FreeRange* free_ranges_ = nullptr;
};

}  // namespace allocator_internal

template <typename T, std::size_t N>
class MyAllocator {
public:
    using value_type = T;

    template <typename U>
    struct rebind {
        using other = MyAllocator<U, N>;
    };

    MyAllocator() : pool_(std::make_shared<allocator_internal::Pool>(BlockSize(), N)) {}

    template <typename U>
    explicit MyAllocator(const MyAllocator<U, N>& /*other*/) : MyAllocator() {}

    MyAllocator(const MyAllocator&) noexcept = default;
    MyAllocator& operator=(const MyAllocator&) noexcept = default;

    T* allocate(std::size_t n) {
        static_assert(alignof(T) <= alignof(std::max_align_t),
                      "over-aligned types are not supported");
        return static_cast<T*>(pool_->Allocate(n));
    }

    void deallocate(T* p, std::size_t n) noexcept { pool_->Deallocate(p, n); }

    friend bool operator==(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return lhs.pool_ == rhs.pool_;
    }

    friend bool operator!=(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return !(lhs == rhs);
    }

private:
    // each block must fit and be aligned for both T and a free list link
    static constexpr std::size_t BlockSize() {
        std::size_t align = std::max(alignof(T), alignof(void*));
        std::size_t size = std::max(sizeof(T), sizeof(void*));
        return (size + align - 1) / align * align;
    }

    // shared by allocator copies
    std::shared_ptr<allocator_internal::Pool> pool_;
};
