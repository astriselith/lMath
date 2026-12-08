#pragma once

#include <cfloat>
#include <climits>
#include <cstdint>
#include <limits>

// Controls inline optimization in statement level
#if defined(__clang__)
// Inline optimization in statement level: has effect now
#define inlining [[clang::always_inline]]
#else
// Inline optimization in statement level: has no effect now
#define inlining
#endif

class Math final {
public:
  Math() = delete;
  Math(const Math &) = delete;
  Math &operator=(const Math &) = delete;
  Math(Math &&) = delete;
  Math &operator=(Math &&) = delete;

  static constexpr double PI = 3.14159265358979323846;
  static constexpr double TAU = 6.28318530717958647692;
  static constexpr double HALF_PI = 1.57079632679489661923;
  static constexpr double QUARTER_PI = 0.78539816339744830962;
  static constexpr double INV_PI = 0.31830988618379067154;
  static constexpr double INV_TAU = 0.15915494309189533577;
  static constexpr double TWO_OVER_PI = 0.63661977236758134308;

  static constexpr double E = 2.7182818284590452354;
  static constexpr double LN2 = 0.69314718055994530942;
  static constexpr double LN10 = 2.30258509299404568402;
  static constexpr double LOG2E = 1.44269504088896340736;
  static constexpr double LOG10E = 0.43429448190325182765;

  static constexpr double SQRT2 = 1.41421356237309504880;
  static constexpr double SQRT3 = 1.73205080756887729353;
  static constexpr double SQRT_HALF = 0.70710678118654752440;
  static constexpr double INV_SQRT2 = 0.70710678118654752440;
  static constexpr double INV_SQRT3 = 0.57735026918962576451;

  static constexpr double PHI = 1.61803398874989484820;
  static constexpr double GOLDEN_RATIO = 1.61803398874989484820;
  static constexpr double EULER_GAMMA = 0.57721566490153286061;
  static constexpr double CATALAN = 0.91596559417721901505;

  static constexpr double DEG2RAD = 0.01745329251994329577;
  static constexpr double RAD2DEG = 57.29577951308232087680;

  static constexpr double EPSILON = 1e-9;
  static constexpr double EPSILON_F = 1e-6f;
  static constexpr double EPSILON_D = 1e-15;
  static constexpr double MACHINE_EPSILON = 2.220446049250313e-16;

  static constexpr double INF = std::numeric_limits<double>::infinity();
  static constexpr double NEG_INF = -std::numeric_limits<double>::infinity();
  static constexpr double NAN_VALUE = std::numeric_limits<double>::quiet_NaN();

  static constexpr int MAX_INT = INT_MAX;
  static constexpr int MIN_INT = INT_MIN;
  static constexpr std::int64_t MAX_I64 = INT64_MAX;
  static constexpr std::int64_t MIN_I64 = INT64_MIN;
  static constexpr std::uint32_t MAX_U32 = UINT32_MAX;
  static constexpr std::uint64_t MAX_U64 = UINT64_MAX;

  static constexpr double MAX_DOUBLE = DBL_MAX;
  static constexpr double MIN_DOUBLE = DBL_MIN;
  static constexpr double MAX_FLOAT = FLT_MAX;
  static constexpr double MIN_FLOAT = FLT_MIN;

  class Matrix {
  public:
    enum : int { DEFAULT = 0, ROW_MAJOR = 1, COLUMN_MAJOR = 2 };
  };

  class Vector {
  public:
    static constexpr int DEFAULT_V2 = 0;
    static constexpr int XY = 1;
    static constexpr int YX = 2;

    static constexpr int DEFAULT_V3 = 3;
    static constexpr int XYZ = 4;
    static constexpr int ZYX = 5;

    static constexpr int DEFAULT_V4 = 6;
    static constexpr int XYZW = 7;
    static constexpr int WXYZ = 8;
    static constexpr int ZYXW = 9;
    static constexpr int WZYX = 10;

    static constexpr int XY_INDEX[2] = {0, 1};
    static constexpr int YX_INDEX[2] = {1, 0};

    static constexpr int XYZ_INDEX[3] = {0, 1, 2};
    static constexpr int ZYX_INDEX[3] = {2, 1, 0};

    static constexpr int XYZW_INDEX[4] = {0, 1, 2, 3};
    static constexpr int WXYZ_INDEX[4] = {3, 0, 1, 2};
    static constexpr int ZYXW_INDEX[4] = {2, 1, 0, 3};
    static constexpr int WZYX_INDEX[4] = {3, 2, 1, 0};

    static const int *format(int type);
  };

  static constexpr std::uint64_t NZ_SEED = UINT64_C(0x9e3779b97f4a7c15);
  static constexpr std::uint64_t XORSHIFT64_STAR = UINT64_C(0x2545F4914F6CDD1D);

  static double sqrt(double x);
  static double rsqrt(double x);
  static double cbrt(double x);
  static double pow(double b, double e);

  static double exp(double x);
  static double exp2(double x);
  static double log(double x);
  static double log2(double x);
  static double log10(double x);

  static double abs(double x);
  static int abs(int x);
  static std::int64_t abs(std::int64_t x);

  static constexpr double min(double a, double b) { return a < b ? a : b; }
  static constexpr double max(double a, double b) { return a > b ? a : b; }
  static constexpr double clamp(double v, double lo, double hi) {
    return v < lo ? lo : (v > hi ? hi : v);
  }

  static double sin(double x);
  static double cos(double x);
  static double tan(double x);
  static double asin(double x);
  static double acos(double x);
  static double atan(double x);
  static double atan2(double y, double x);
  static double sinh(double x);
  static double cosh(double x);
  static double tanh(double x);

  static double floor(double x);
  static double ceil(double x);
  static double round(double x);
  static double trunc(double x);
  static double fract(double x);
  static double mod(double x, double y);
  static double fmod(double x, double y);
  static double remainder(double x, double y);

  static double sign(double x);
  static double copysign(double mag, double s);
  static double step(double edge, double x);
  static double smoothstep(double e0, double e1, double x);
  static double smootherstep(double e0, double e1, double x);

  static constexpr double radians(double deg) { return deg * DEG2RAD; }
  static constexpr double degrees(double rad) { return rad * RAD2DEG; }
  static double wrapAngle(double radians);
  static double deltaAngle(double a, double b);

  static constexpr double lerp(double a, double b, double t) {
    return a + (b - a) * t;
  }
  static double inverseLerp(double a, double b, double v);
  static double remap(double v, double a0, double b0, double a1, double b1);

  static double moveTowards(double cur, double target, double maxDelta);
  static double moveTowardsAngle(double cur, double target, double maxDelta);
  static double pingPong(double t, double length);
  static double repeat(double t, double length);

  static double hypot(double x, double y);
  static double hypot(double x, double y, double z);

  static bool isPowerOfTwo(int x);
  static bool isPowerOfTwo(std::int64_t x);
  static int nextPowerOfTwo(int x);
  static int closestPowerOfTwo(int x);

  static bool approxEqual(double a, double b, double eps = 1e-9);
  static bool isZero(double x, double eps = 1e-9);

  static bool isNaN(double x);
  static bool isInf(double x);
  static bool isFinite(double x);

  static double nextafter(double from, double to);
  static int nextafter(int from, int to);
  static std::int64_t nextafter(std::int64_t from, std::int64_t to);

  static std::uint64_t xorshift64_star(std::uint64_t &state);

  static int random();
  static int randomRange(int min, int max);
  static std::uint64_t randomBellow(std::uint64_t bound);

  static int random(std::uint64_t &seed);
  static int randomRange(std::uint64_t &seed, int min, int max);
  static std::uint64_t randomBellow(std::uint64_t &state, std::uint64_t bound);
};