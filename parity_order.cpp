#include "parity_order.hpp"

#if defined(__x86_64__) || defined(_M_X64)
#include <xmmintrin.h>

int reorder_by_index_parity(const float* input, float* output, std::size_t count) noexcept
{
    if (input == nullptr || output == nullptr || count == 0) {
        return 1;
    }

    float* even = output;
    float* odd = output + (count / 2 + count % 2);
    std::size_t i = 0;

    for (; count - i >= 8; i += 8) {
        const __m128 first = _mm_loadu_ps(input + i);
        const __m128 second = _mm_loadu_ps(input + i + 4);
        const __m128 evens = _mm_shuffle_ps(first, second, _MM_SHUFFLE(2, 0, 2, 0));
        const __m128 odds = _mm_shuffle_ps(first, second, _MM_SHUFFLE(3, 1, 3, 1));
        _mm_storeu_ps(even, evens);
        _mm_storeu_ps(odd, odds);
        even += 4;
        odd += 4;
    }

    for (; count - i >= 2; i += 2) {
        _mm_store_ss(even++, _mm_load_ss(input + i));
        _mm_store_ss(odd++, _mm_load_ss(input + i + 1));
    }
    if (i < count) {
        _mm_store_ss(even, _mm_load_ss(input + i));
    }
    return 0;
}
#else
#error "Lab 3.2 requires an x86-64 build. On Apple silicon target x86_64, or use Docker linux/amd64."
#endif
