#pragma once

#include <memory_resource>
#include <map>
#include <cstddef>
#include <cstdlib>

class FixedMemoryResource : public std::pmr::memory_resource {
public:
    FixedMemoryResource() = default;
    ~FixedMemoryResource();

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void  do_deallocate(void* p, size_t bytes, size_t alignment) override;
    bool  do_is_equal(const std::pmr::memory_resource& other) const noexcept override {
        return this == &other;
    }

private:
    struct BlockInfo {
        size_t size;
        bool is_free;
    };

    std::map<void*, BlockInfo> allocations_;
};
