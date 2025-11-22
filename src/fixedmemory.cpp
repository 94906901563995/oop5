#include "fixedmemory.h"

FixedMemoryResource::~FixedMemoryResource() {
    for (auto& entry : allocations_) {
        std::free(entry.first);
    }
}

void* FixedMemoryResource::do_allocate(size_t bytes, size_t) {
    for (auto& [ptr, info] : allocations_) {
        if (info.is_free && info.size >= bytes) {
            info.is_free = false;
            return ptr;
        }
    }

    void* p = std::malloc(bytes);
    allocations_[p] = BlockInfo{ bytes, false };
    return p;
}

void FixedMemoryResource::do_deallocate(void* p, size_t, size_t) {
    auto it = allocations_.find(p);
    if (it != allocations_.end()) {
        it->second.is_free = true;
    }
}