#include "math_utils.h"

#if defined(__x86_64__) || defined(_M_X64)
#include <immintrin.h>
#endif

namespace gdo::common::math {

void simd_dot_product(const float* a, const float* b, size_t n, float* result) {
    float sum = 0.0f;
    size_t i = 0;
#if defined(__x86_64__) || defined(_M_X64)
    __m128 acc = _mm_setzero_ps();
    for (; i + 4 <= n; i += 4) {
        __m128 va = _mm_loadu_ps(&a[i]);
        __m128 vb = _mm_loadu_ps(&b[i]);
        __m128 prod = _mm_mul_ps(va, vb);
        acc = _mm_add_ps(acc, prod);
    }
    float temp[4];
    _mm_storeu_ps(temp, acc);
    sum = temp[0] + temp[1] + temp[2] + temp[3];
#endif
    for (; i < n; ++i) sum += a[i] * b[i];
    *result = sum;
}

void simd_normalize(float* v, size_t n) {
    float mag_sq = 0.0f;
    simd_dot_product(v, v, n, &mag_sq);
    float mag = std::sqrt(mag_sq);
    if (mag > 0.0f) {
        for (size_t i = 0; i < n; ++i) v[i] /= mag;
    }
}

} // namespace gdo::common::math
