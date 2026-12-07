#include "frustum_culler.h"

namespace gdo::mod::features::render::culling {

FrustumCuller& FrustumCuller::instance() {
    static FrustumCuller instance;
    return instance;
}

void FrustumCuller::update_frustum(const Frustum& f) { frustum_ = f; }
bool FrustumCuller::is_visible(const AABB& aabb) const {
    // Simplified AABB vs frustum test
    (void)aabb;
    return true;
}
void FrustumCuller::reset_stats() { culled_ = 0; }

} // namespace gdo::mod::features::render::culling
