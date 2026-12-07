#include <iostream>
#include <cassert>
#include "common/math/math_utils.h"

int main() {
    gdo::common::math::Vec2 v{3.0f, 4.0f};
    float l = gdo::common::math::length(v);
    assert(l > 4.99f && l < 5.01f);
    std::cout << "test_math: PASSED\n";
    return 0;
}
