#pragma once
#include <vector>
#include <cstdint>

namespace gdo::mod::features::level::cleanup {

class UnusedRemover {
public:
    static UnusedRemover& instance();
    std::vector<uint32_t> find_unused_groups(const std::vector<uint32_t>& usedGroups);
    size_t remove_unused_objects(std::vector<uint32_t>& objectIds);

private:
    UnusedRemover() = default;
};

} // namespace gdo::mod::features::level::cleanup
