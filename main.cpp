
#include <iostream>
#include <vector>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <cstddef>
#include <string>
#include "operations.h"

namespace simd_project
{

        void ApplyHighway(
        Op op,
        const float *a,
        const float *b,
        const float *c,
        float *out,
        std::size_t n);

}

using simd_project::Op;

void ApplyScalar(
    Op op,
    const float *a,
    const float *b,
    const float *c,
    float *out,
    std::size_t n)
{
    for (std::size_t i = 0; i < n; ++i)
    {
        switch (op)
        {
        case Op::Add:
            out[i] = a[i] + b[i];
            break;
        case Op::Sub:
            out[i] = a[i] - b[i];
            break;
        case Op::Mul:
            out[i] = a[i] * b[i];
            break;
        case Op::Div:
            out[i] = a[i] / b[i];
            break;
        case Op::Min:
            out[i] = std::min(a[i], b[i]);
            break;
        case Op::Max:
            out[i] = std::max(a[i], b[i]);
            break;
        case Op::AbsDiff:
            out[i] = std::fabs(a[i] - b[i]);
            break;
        case Op::Sqrt:
            out[i] = std::sqrt(a[i]);
            break;
        case Op::FMA:
            out[i] = a[i] * b[i] + c[i];
            break;
        }
    }
}

using Function = void (*)(
    Op, const float *, const float *, const float *,
    float *, std::size_t);

using Clock = std::chrono::steady_clock;

double Benchmark(
    Function function,
    Op op,
    const std::vector<float> &a,
    const std::vector<float> &b,
    const std::vector<float> &c,
    std::vector<float> &output,
    int trials)
{
    std::vector<double> times;

    // Warm-up
    function(op, a.data(), b.data(), c.data(),
             output.data(), a.size());

    for (int t = 0; t < trials; ++t)
    {
        auto start = Clock::now();

        function(op, a.data(), b.data(), c.data(),
                 output.data(), a.size());

        auto stop = Clock::now();

        double elapsed =
            std::chrono::duration<double, std::milli>(
                stop - start)
                .count();

        times.push_back(elapsed);
    }

    std::sort(times.begin(), times.end());

    return times[times.size() / 2];
}

std::string Name(Op op)
{
    switch (op)
    {
    case Op::Add:
        return "Addition";
    case Op::Sub:
        return "Subtraction";
    case Op::Mul:
        return "Multiplication";
    case Op::Div:
        return "Division";
    case Op::Min:
        return "Minimum";
    case Op::Max:
        return "Maximum";
    case Op::AbsDiff:
        return "Absolute difference";
    case Op::Sqrt:
        return "Square root";
    case Op::FMA:
        return "Fused multiply-add";
    }
    return "Unknown";
}

int main()
{
    constexpr std::size_t N = 1 << 22;
    constexpr int TRIALS = 11;

    std::vector<float> a(N), b(N), c(N);
    std::vector<float> scalar(N), highway(N);

    // Deterministic input data.
    for (std::size_t i = 0; i < N; ++i)
    {
        a[i] = 1.0f + float(i % 100) / 100.0f;
        b[i] = 2.0f + float(i % 80) / 100.0f;
        c[i] = 0.5f + float(i % 50) / 100.0f;
    }

    const Op operations[] = {
        Op::Add, Op::Sub, Op::Mul, Op::Div,
        Op::Min, Op::Max, Op::AbsDiff, Op::Sqrt, Op::FMA};

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "\n========== HIGHWAY vs SCALAR ==========\n";
    std::cout << "Elements: " << N << "\n";
    std::cout << "Trials: " << TRIALS << "\n\n";

    std::cout
        << std::left
        << std::setw(23) << "Operation"
        << std::right
        << std::setw(12) << "Scalar ms"
        << std::setw(12) << "Highway ms"
        << std::setw(12) << "Speedup"
        << std::setw(12) << "Max error"
        << "\n";

    std::cout << std::string(71, '-') << "\n";

    for (Op op : operations)
    {

        double scalarTime = Benchmark(
            ApplyScalar, op, a, b, c, scalar, TRIALS);

        double highwayTime = Benchmark(
            simd_project::ApplyHighway,
            op, a, b, c, highway, TRIALS);

        float maxError = 0.0f;

        for (std::size_t i = 0; i < N; ++i)
        {
            maxError = std::max(
                maxError,
                std::fabs(scalar[i] - highway[i]));
        }

        double speedup = scalarTime / highwayTime;

        std::cout
            << std::left << std::setw(23) << Name(op)
            << std::right
            << std::setw(12) << scalarTime
            << std::setw(12) << highwayTime
            << std::setw(11) << speedup << "x"
            << std::setw(12) << maxError
            << "\n";
    }

    std::cout << "=======================================\n";

    return 0;
}
