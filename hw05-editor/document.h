#pragma once

#include <algorithm>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

#include "primitives.h"

using PrimitiveId = std::size_t;

// model: the document owns its primitives and gives each one an id
class Document {
public:
    struct Entry {
        PrimitiveId id;
        std::unique_ptr<Primitive> primitive;
    };

    PrimitiveId Add(std::unique_ptr<Primitive> primitive) {
        PrimitiveId id = next_id_++;
        entries_.push_back({id, std::move(primitive)});
        return id;
    }

    void Remove(PrimitiveId id) {
        auto it = std::find_if(entries_.begin(), entries_.end(),
                               [id](const Entry& entry) { return entry.id == id; });
        if (it != entries_.end()) {
            entries_.erase(it);
        }
    }

    [[nodiscard]] const std::vector<Entry>& Primitives() const { return entries_; }

private:
    std::vector<Entry> entries_;
    PrimitiveId next_id_ =
        1;  // ids are not reused, so a stale id never points to another primitive
};
