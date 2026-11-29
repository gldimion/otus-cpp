#pragma once

#include <cstddef>
#include <cstdlib>
#include <memory>
#include <new>
#include <stack>
#include <vector>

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
        Pool& pool = *pool_;
        if (n == 1 && !pool.free.empty()) {
            T* p = pool.free.top();
            pool.free.pop();
            return p;
        }
        if (n > N) {
            throw std::bad_alloc();
        }
        if (pool.last == nullptr || pool.last->used + n > N) {
            pool.AddChunk();
        }
        T* p = pool.last->data + pool.last->used;
        pool.last->used += n;
        return p;
    }

    void deallocate(T* p, std::size_t n) {
        for (std::size_t i = 0; i < n; ++i) {
            pool_->free.push(p + i);
        }
    }

    friend bool operator==(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return lhs.pool_ == rhs.pool_;
    }

    friend bool operator!=(const MyAllocator& lhs, const MyAllocator& rhs) noexcept {
        return !(lhs == rhs);
    }

private:
    struct Chunk {
        T* data;
        std::size_t used;
        Chunk* prev;
    };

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
            chunk->data = static_cast<T*>(std::malloc(N * sizeof(T)));
            if (chunk->data == nullptr) {
                delete chunk;
                throw std::bad_alloc();
            }
            last = chunk;
        }

        Chunk* last = nullptr;
        std::stack<T*, std::vector<T*>> free;
    };

    std::shared_ptr<Pool> pool_;
};
