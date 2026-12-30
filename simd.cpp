
#include <cstddef>
#include <cmath>
#include <algorithm>
#undef HWY_TARGET_INCLUDE
#define HWY_TARGET_INCLUDE "simd.cpp"

#include "hwy/foreach_target.h"
#include "hwy/highway.h"
#include "operations.h"

HWY_BEFORE_NAMESPACE();

namespace simd_project
{
    namespace HWY_NAMESPACE
    {

        namespace hn = hwy::HWY_NAMESPACE;

        void Apply(
            Op op,
            const float *a,
            const float *b,
            const float *c,
            float *out,
            std::size_t n)
        {
            const hn::ScalableTag<float> d;
            const std::size_t N = hn::Lanes(d);

            std::size_t i = 0;

// Binary operations.
#define HWY_BINARY_CASE(OP, VEXPR, SEXPR)       \
    case Op::OP:                                \
    {                                           \
        for (; i + N <= n; i += N)              \
        {                                       \
            const auto x = hn::LoadU(d, a + i); \
            const auto y = hn::LoadU(d, b + i); \
            hn::StoreU((VEXPR), d, out + i);    \
        }                                       \
        for (; i < n; ++i)                      \
            out[i] = (SEXPR);                   \
        break;                                  \
    }

// Unary operations.
#define HWY_UNARY_CASE(OP, VEXPR, SEXPR)        \
    case Op::OP:                                \
    {                                           \
        for (; i + N <= n; i += N)              \
        {                                       \
            const auto x = hn::LoadU(d, a + i); \
            hn::StoreU((VEXPR), d, out + i);    \
        }                                       \
        for (; i < n; ++i)                      \
            out[i] = (SEXPR);                   \
        break;                                  \
    }

            switch (op)
            {

                HWY_BINARY_CASE(Add,
                                hn::Add(x, y), a[i] + b[i])

                HWY_BINARY_CASE(Sub,
                                hn::Sub(x, y), a[i] - b[i])

                HWY_BINARY_CASE(Mul,
                                hn::Mul(x, y), a[i] * b[i])

                HWY_BINARY_CASE(Div,
                                hn::Div(x, y), a[i] / b[i])

                HWY_BINARY_CASE(Min,
                                hn::Min(x, y), std::min(a[i], b[i]))

                HWY_BINARY_CASE(Max,
                                hn::Max(x, y), std::max(a[i], b[i]))

                HWY_BINARY_CASE(AbsDiff,
                                hn::Abs(hn::Sub(x, y)),
                                (a[i] > b[i] ? a[i] - b[i] : b[i] - a[i]))

                HWY_UNARY_CASE(Sqrt,
                               hn::Sqrt(x), std::sqrt(a[i]))

            case Op::FMA:
            {
                for (; i + N <= n; i += N)
                {
                    const auto x = hn::LoadU(d, a + i);
                    const auto y = hn::LoadU(d, b + i);
                    const auto z = hn::LoadU(d, c + i);

                    hn::StoreU(hn::MulAdd(x, y, z), d, out + i);
                }

                for (; i < n; ++i)
                {
                    out[i] = a[i] * b[i] + c[i];
                }
                break;
            }
            }

#undef HWY_BINARY_CASE
#undef HWY_UNARY_CASE
        }

    } // namespace HWY_NAMESPACE
} // namespace simd_project

HWY_AFTER_NAMESPACE();

#if HWY_ONCE

namespace simd_project
{

    HWY_EXPORT(Apply);

    void ApplyHighway(
        Op op,
        const float *a,
        const float *b,
        const float *c,
        float *out,
        std::size_t n)
    {
        HWY_DYNAMIC_DISPATCH(Apply)(op, a, b, c, out, n);
    }

}

#endif
