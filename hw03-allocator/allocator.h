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
    Pool(std::size_t block_size, std::size_t blocks_per_chunk, Pool* next)
        : block_size_(block_size), blocks_per_chunk_(blocks_per_chunk), next_(next) {}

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

    [[nodiscard]] std::size_t block_size() const { return block_size_; }
    [[nodiscard]] Pool* next() const { return next_; }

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
    Pool* next_;  // next pool in the PoolResource list
};

// pools for elements of different sizes, a pool is created on the first request of its size
class PoolResource {
public:
    PoolResource() = default;
    PoolResource(const PoolResource&) = delete;
    PoolResource& operator=(const PoolResource&) = delete;

    ~PoolResource() {
        while (pools_ != nullptr) {
            Pool* next = pools_->next();
            delete pools_;
            pools_ = next;
        }
    }

    void* Allocate(std::size_t n, std::size_t size, std::size_t alignment,
                   std::size_t blocks_per_chunk) {
        std::size_t block_size = BlockSize(size, alignment);
        Pool* pool = FindPool(block_size);
        if (pool == nullptr) {
            pool = pools_ = new Pool(block_size, blocks_per_chunk, pools_);  // new head of the list
        }
        return pool->Allocate(n);
    }

    void Deallocate(void* p, std::size_t n, std::size_t size, std::size_t alignment) noexcept {
        FindPool(BlockSize(size, alignment))->Deallocate(p, n);
    }

private:
    // each block must fit and be aligned for both the element and a free list link
    static std::size_t BlockSize(std::size_t size, std::size_t alignment) {
        std::size_t align = std::max(alignment, alignof(void*));
        size = std::max(size, sizeof(void*));
        return (size + align - 1) / align * align;
    }

    [[nodiscard]] Pool* FindPool(std::size_t block_size) const noexcept {
        for (Pool* pool = pools_; pool != nullptr; pool = pool->next()) {
            if (pool->block_size() == block_size) {
                return pool;
            }
        }
        return nullptr;
    }

    Pool* pools_ = nullptr;
};

}  // namespace allocator_internal

template <typename T, std::size_t N>
class MyAllocator {
    static_assert(N > 0, "a chunk must hold at least one element");

public:
    using value_type = T;

    template <typename U>
    struct rebind {
        using other = MyAllocator<U, N>;
    };

    MyAllocator() : resource_(std::make_shared<allocator_internal::PoolResource>()) {}

    // a rebound copy shares memory with the original
    template <typename U>
    explicit MyAllocator(const MyAllocator<U, N>& other) noexcept : resource_(other.resource_) {}

    MyAllocator(const MyAllocator&) noexcept = default;
    MyAllocator& operator=(const MyAllocator&) noexcept = default;

    T* allocate(std::size_t n) {
        static_assert(alignof(T) <= alignof(std::max_align_t),
                      "over-aligned types are not supported");
        return static_cast<T*>(resource_->Allocate(n, sizeof(T), alignof(T), N));
    }

    void deallocate(T* p, std::size_t n) noexcept {
        resource_->Deallocate(p, n, sizeof(T), alignof(T));
    }

    friend bool operator==(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return lhs.resource_ == rhs.resource_;
    }

    friend bool operator!=(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return !(lhs == rhs);
    }

    // allocators of different types are equal when they share memory
    template <typename U>
    friend bool operator==(const MyAllocator& lhs, const MyAllocator<U, N>& rhs) noexcept {
        return lhs == MyAllocator(rhs);
    }

    template <typename U>
    friend bool operator!=(const MyAllocator& lhs, const MyAllocator<U, N>& rhs) noexcept {
        return !(lhs == rhs);
    }

private:
    // lets rebound copies read resource_ of other MyAllocator types
    template <typename U, std::size_t M>
    friend class MyAllocator;

    // shared by allocator copies and rebinds
    std::shared_ptr<allocator_internal::PoolResource> resource_;
};
