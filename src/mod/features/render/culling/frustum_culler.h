#pragma once
#include "common/math/math_utils.h"

namespace gdo::mod::features::render::culling {

struct AABB {
    gdo::common::math::Vec3 min;
    gdo::common::math::Vec3 max;
};

struct Frustum {
    gdo::common::math::Vec4 planes[6];
};

class FrustumCuller {
public:
    static FrustumCuller& instance();
    void update_frustum(const Frustum& f);
    bool is_visible(const AABB& aabb) const;
    size_t cull_count() const { return culled_; }
    void reset_stats();

private:
    FrustumCuller() = default;
    Frustum frustum_{};
    size_t culled_ = 0;
};

} // namespace gdo::mod::features::render::culling
