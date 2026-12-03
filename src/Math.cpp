#include "Math.hpp"
#include <cmath>
#include <chrono>
#include <climits>

#ifndef __SIZEOF_INT128__
    #include <boost/multiprecision/cpp_int.hpp>
    using __uint128_t = boost::multiprecision::uint128_t;
#else
    using __uint128_t = unsigned __int128;
#endif

double Math::sqrt(double x) { return std::sqrt(x); }
double Math::rsqrt(double x) { return 1.0 / std::sqrt(x); }
double Math::cbrt(double x) { return std::cbrt(x); }
double Math::pow(double b, double e) { return std::pow(b, e); }

double Math::exp(double x) { return std::exp(x); }
double Math::exp2(double x) { return std::exp2(x); }
double Math::log(double x) { return std::log(x); }
double Math::log2(double x) { return std::log2(x); }
double Math::log10(double x) { return std::log10(x); }

double Math::abs(double x) { return std::fabs(x); }
int Math::abs(int x) { return x < 0 ? -x : x; }
std::int64_t Math::abs(std::int64_t x) { return x < 0 ? -x : x; }

double Math::sin(double x) { return std::sin(x); }
double Math::cos(double x) { return std::cos(x); }
double Math::tan(double x) { return std::tan(x); }
double Math::asin(double x) { return std::asin(x); }
double Math::acos(double x) { return std::acos(x); }
double Math::atan(double x) { return std::atan(x); }
double Math::atan2(double y, double x) { return std::atan2(y, x); }
double Math::sinh(double x) { return std::sinh(x); }
double Math::cosh(double x) { return std::cosh(x); }
double Math::tanh(double x) { return std::tanh(x); }

double Math::floor(double x) { return std::floor(x); }
double Math::ceil(double x) { return std::ceil(x); }
double Math::round(double x) { return std::round(x); }
double Math::trunc(double x) { return std::trunc(x); }
double Math::fract(double x) { return x - std::floor(x); }
double Math::mod(double x, double y) { return x - y * std::floor(x / y); }
double Math::fmod(double x, double y) { return std::fmod(x, y); }
double Math::remainder(double x, double y) { return std::remainder(x, y); }

double Math::sign(double x) { return x > 0.0 ? 1.0 : (x < 0.0 ? -1.0 : 0.0); }
double Math::copysign(double mag, double s) { return std::copysign(mag, s); }
double Math::step(double edge, double x) { return x < edge ? 0.0 : 1.0; }

double Math::smoothstep(double e0, double e1, double x) {
    double t = clamp((x - e0) / (e1 - e0), 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}

double Math::smootherstep(double e0, double e1, double x) {
    double t = clamp((x - e0) / (e1 - e0), 0.0, 1.0);
    return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

double Math::wrapAngle(double radians) {
    double r = mod(radians, TAU);
    if (r > PI) r -= TAU;
    return r;
}

double Math::deltaAngle(double a, double b) {
    return wrapAngle(b - a);
}

double Math::inverseLerp(double a, double b, double v) {
    if (a == b) return 0.0;
    return clamp((v - a) / (b - a), 0.0, 1.0);
}

double Math::remap(double v, double a0, double b0, double a1, double b1) {
    return a1 + (v - a0) * (b1 - a1) / (b0 - a0);
}

double Math::moveTowards(double cur, double target, double maxDelta) {
    double d = target - cur;
    if (std::fabs(d) <= maxDelta) return target;
    return cur + sign(d) * maxDelta;
}

double Math::moveTowardsAngle(double cur, double target, double maxDelta) {
    double d = deltaAngle(cur, target);
    if (std::fabs(d) <= maxDelta) return target;
    return cur + sign(d) * maxDelta;
}

double Math::pingPong(double t, double length) {
    double t2 = mod(t, length * 2.0);
    return length - std::fabs(t2 - length);
}

double Math::repeat(double t, double length) {
    return clamp(t - std::floor(t / length) * length, 0.0, length);
}

double Math::hypot(double x, double y) {
    return std::hypot(x, y);
}

double Math::hypot(double x, double y, double z) {
    return std::sqrt(x*x + y*y + z*z);
}

bool Math::isPowerOfTwo(int x) {
    return x > 0 && (x & (x - 1)) == 0;
}

bool Math::isPowerOfTwo(std::int64_t x) {
    return x > 0 && (x & (x - 1)) == 0;
}

int Math::nextPowerOfTwo(int x) {
    if (x <= 1) return 1;
    x--;
    x |= x >> 1; x |= x >> 2; x |= x >> 4;
    x |= x >> 8; x |= x >> 16;
    return x + 1;
}

int Math::closestPowerOfTwo(int x) {
    int lo = 1;
    while (lo < x) lo <<= 1;
    int hi = lo;
    lo >>= 1;
    return (x - lo) < (hi - x) ? lo : hi;
}

bool Math::approxEqual(double a, double b, double eps) {
    return std::fabs(a - b) < eps;
}

bool Math::isZero(double x, double eps) {
    return std::fabs(x) < eps;
}

bool Math::isNaN(double x) { return std::isnan(x); }
bool Math::isInf(double x) { return std::isinf(x); }
bool Math::isFinite(double x) { return std::isfinite(x); }

double Math::nextafter(double from, double to) {
    return std::nextafter(from, to);
}

int Math::nextafter(int from, int to) {
    if (from < to) return from == INT_MAX ? from : from + 1;
    if (from > to) return from == INT_MIN ? from : from - 1;
    return to;
}

std::int64_t Math::nextafter(std::int64_t from, std::int64_t to) {
    if (from < to) return from == INT64_MAX ? from : from + 1;
    if (from > to) return from == INT64_MIN ? from : from - 1;
    return to;
}

int Math::random() {
    auto now = std::chrono::high_resolution_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        now.time_since_epoch()).count();
    std::uint64_t seed = static_cast<std::uint64_t>(ns);
    if (seed == 0) seed = 1;

    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    std::uint64_t r = seed * 0x2545F4914F6CDD1DULL;
    return int(r >> 63);
}

int Math::randomRange(int min, int max) {
    if (max <= min) return min;

    auto now = std::chrono::high_resolution_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        now.time_since_epoch()).count();
    std::uint64_t seed = static_cast<std::uint64_t>(ns);
    if (seed == 0) seed = 1;

    std::uint64_t range = std::uint64_t(max) - std::uint64_t(min) + 1;

    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    std::uint64_t r = seed * 0x2545F4914F6CDD1DULL;

    std::uint64_t scaled = std::uint64_t(__uint128_t(r) * range >> 64);
    return min + int(scaled);
}

int Math::random(std::uint64_t& seed) {
    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    std::uint64_t r = seed * 0x2545F4914F6CDD1DULL;
    return int(r >> 63);
}

int Math::randomRange(std::uint64_t& seed, int min, int max) {
    if (max <= min) return min;

    std::uint64_t range = std::uint64_t(max) - std::uint64_t(min) + 1;

    seed ^= seed >> 12;
    seed ^= seed << 25;
    seed ^= seed >> 27;
    std::uint64_t r = seed * 0x2545F4914F6CDD1DULL;

    std::uint64_t scaled = std::uint64_t(__uint128_t(r) * range >> 64);
    return min + int(scaled);
}