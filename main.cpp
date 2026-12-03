#include <cstdio>
#include <string>
#include <vector>
#include <unordered_map>
#include "Math.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include "Vector4.hpp"
#include "Matrix2.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"
#include "Quaternion.hpp"

static int passed = 0;
static int failed = 0;

static std::unordered_map<std::string, std::vector<std::string>> failsByTag;

static void check(bool cond, const char *tag, const char *name)
{
    if (cond)
    {
        passed++;
    }
    else
    {
        failed++;
        failsByTag[tag].push_back(name);
    }
}

static bool approx(double a, double b, double eps = 1e-6)
{
    return Math::abs(a - b) < eps;
}

static void printFails()
{
    if (failsByTag.empty())
        return;

    std::printf("\n=== Falhas ===\n");
    for (const auto &pair : failsByTag)
    {
        std::printf("fails: %s\n", pair.first.c_str());
        for (const auto &name : pair.second)
        {
            std::printf("  - %s\n", name.c_str());
        }
    }
}

// ============================================================
// MATH
// ============================================================

static void testMathBasic()
{
    const char *T = "Math.Basic";

    check(approx(Math::sqrt(4.0), 2.0), T, "sqrt");
    check(approx(Math::sqrt(0.0), 0.0), T, "sqrt 0");
    check(approx(Math::rsqrt(4.0), 0.5), T, "rsqrt");
    check(approx(Math::cbrt(27.0), 3.0), T, "cbrt");
    check(approx(Math::cbrt(-27.0), -3.0), T, "cbrt negativo");
    check(approx(Math::pow(2.0, 10.0), 1024.0), T, "pow");
    check(approx(Math::pow(2.0, 0.5), Math::SQRT2), T, "pow fracionário");

    check(approx(Math::exp(0.0), 1.0), T, "exp 0");
    check(approx(Math::exp(1.0), Math::E), T, "exp 1");
    check(approx(Math::exp2(3.0), 8.0), T, "exp2");
    check(approx(Math::log(Math::E), 1.0), T, "log");
    check(approx(Math::log2(8.0), 3.0), T, "log2");
    check(approx(Math::log10(100.0), 2.0), T, "log10");
    check(approx(Math::log2(Math::pow(2.0, 20.0)), 20.0), T, "log2 roundtrip");

    check(approx(Math::abs(-3.5), 3.5), T, "abs double");
    check(Math::abs(-5) == 5, T, "abs int");
    check(Math::abs(std::int64_t(-7)) == 7, T, "abs int64");
    check(Math::abs(std::int64_t(-9000000000LL)) == 9000000000LL, T, "abs int64 grande");

    check(approx(Math::min(2.0, 5.0), 2.0), T, "min");
    check(approx(Math::max(2.0, 5.0), 5.0), T, "max");
    check(approx(Math::clamp(10.0, 0.0, 5.0), 5.0), T, "clamp alto");
    check(approx(Math::clamp(-10.0, 0.0, 5.0), 0.0), T, "clamp baixo");
    check(approx(Math::clamp(3.0, 0.0, 5.0), 3.0), T, "clamp dentro");
}

static void testMathTrig()
{
    const char *T = "Math.Trig";

    check(approx(Math::sin(0.0), 0.0), T, "sin 0");
    check(approx(Math::cos(0.0), 1.0), T, "cos 0");
    check(approx(Math::tan(0.0), 0.0), T, "tan 0");
    check(approx(Math::sin(Math::HALF_PI), 1.0), T, "sin π/2");
    check(approx(Math::cos(Math::PI), -1.0), T, "cos π");
    check(approx(Math::atan2(1.0, 1.0), Math::QUARTER_PI), T, "atan2");

    check(approx(Math::sinh(0.0), 0.0), T, "sinh 0");
    check(approx(Math::cosh(0.0), 1.0), T, "cosh 0");
    check(approx(Math::tanh(0.0), 0.0), T, "tanh 0");
    check(approx(Math::tanh(100.0), 1.0), T, "tanh saturação");

    double angle = 1.234;
    double s = Math::sin(angle);
    double c = Math::cos(angle);
    check(approx(s * s + c * c, 1.0), T, "sin²+cos² = 1");
    check(approx(Math::sin(2.0 * angle), 2.0 * s * c), T, "sin(2x) = 2sin(x)cos(x)");

    check(approx(Math::asin(Math::sin(0.5)), 0.5), T, "asin(sin(x))");
    check(approx(Math::acos(Math::cos(0.5)), 0.5), T, "acos(cos(x))");
    check(approx(Math::atan(Math::tan(0.5)), 0.5), T, "atan(tan(x))");
}

static void testMathRounding()
{
    const char *T = "Math.Rounding";

    check(approx(Math::floor(2.7), 2.0), T, "floor positivo");
    check(approx(Math::floor(-2.3), -3.0), T, "floor negativo");
    check(approx(Math::ceil(2.1), 3.0), T, "ceil positivo");
    check(approx(Math::ceil(-2.7), -2.0), T, "ceil negativo");
    check(approx(Math::round(2.5), 3.0), T, "round 2.5");
    check(approx(Math::round(-2.5), -3.0), T, "round -2.5");
    check(approx(Math::trunc(-2.7), -2.0), T, "trunc");
    check(approx(Math::fract(2.75), 0.75), T, "fract positivo");
    check(approx(Math::fract(-2.75), 0.25), T, "fract negativo");
    check(approx(Math::mod(-5.0, 3.0), 1.0), T, "mod");
    check(approx(Math::fmod(-5.0, 3.0), -2.0), T, "fmod");
    check(approx(Math::remainder(5.5, 2.0), -0.5), T, "remainder");
    check(approx(Math::remainder(-5.5, 2.0), 0.5), T, "remainder negativo");
}

static void testMathInterpolation()
{
    const char *T = "Math.Interpolation";

    check(approx(Math::sign(-5.0), -1.0), T, "sign negativo");
    check(approx(Math::sign(5.0), 1.0), T, "sign positivo");
    check(approx(Math::sign(0.0), 0.0), T, "sign zero");
    check(approx(Math::copysign(3.0, -1.0), -3.0), T, "copysign");
    check(approx(Math::step(0.5, 0.7), 1.0), T, "step alto");
    check(approx(Math::step(0.5, 0.3), 0.0), T, "step baixo");
    check(approx(Math::smoothstep(0.0, 1.0, 0.5), 0.5), T, "smoothstep meio");
    check(approx(Math::smoothstep(0.0, 1.0, 0.0), 0.0), T, "smoothstep 0");
    check(approx(Math::smoothstep(0.0, 1.0, 1.0), 1.0), T, "smoothstep 1");
    check(approx(Math::smootherstep(0.0, 1.0, 0.5), 0.5), T, "smootherstep meio");

    check(approx(Math::lerp(0.0, 10.0, 0.5), 5.0), T, "lerp 0.5");
    check(approx(Math::lerp(0.0, 10.0, 0.0), 0.0), T, "lerp 0");
    check(approx(Math::lerp(0.0, 10.0, 1.0), 10.0), T, "lerp 1");
    check(approx(Math::inverseLerp(0.0, 10.0, 5.0), 0.5), T, "inverseLerp");
    check(approx(Math::remap(5.0, 0.0, 10.0, 0.0, 100.0), 50.0), T, "remap");
}

static void testMathAngles()
{
    const char *T = "Math.Angles";

    check(approx(Math::radians(180.0), Math::PI), T, "radians 180");
    check(approx(Math::radians(90.0), Math::HALF_PI), T, "radians 90");
    check(approx(Math::degrees(Math::PI), 180.0), T, "degrees π");
    check(approx(Math::degrees(Math::HALF_PI), 90.0), T, "degrees π/2");

    check(approx(Math::wrapAngle(7.0), 7.0 - Math::TAU), T, "wrapAngle");
    check(approx(Math::wrapAngle(1.0), 1.0), T, "wrapAngle dentro");
    check(approx(Math::deltaAngle(0.0, 0.1), 0.1), T, "deltaAngle");
    check(approx(Math::deltaAngle(0.0, Math::TAU - 0.1), -0.1), T, "deltaAngle wrap");

    check(approx(Math::moveTowards(0.0, 10.0, 3.0), 3.0), T, "moveTowards");
    check(approx(Math::moveTowards(0.0, 2.0, 3.0), 2.0), T, "moveTowards passa");
    check(approx(Math::moveTowardsAngle(0.0, 1.0, 0.3), 0.3), T, "moveTowardsAngle");
    check(approx(Math::pingPong(0.5, 1.0), 0.5), T, "pingPong sobe");
    check(approx(Math::pingPong(1.5, 1.0), 0.5), T, "pingPong desce");
    check(approx(Math::repeat(2.5, 1.0), 0.5), T, "repeat");
}

static void testMathDistance()
{
    const char *T = "Math.Distance";

    check(approx(Math::hypot(3.0, 4.0), 5.0), T, "hypot 3-4-5");
    check(approx(Math::hypot(0.0, 0.0), 0.0), T, "hypot 0");
    check(approx(Math::hypot(2.0, 3.0, 6.0), 7.0), T, "hypot 3D");
    check(approx(Math::hypot(1.0, 0.0, 0.0), 1.0), T, "hypot unitário");
}

static void testMathPowerOfTwo()
{
    const char *T = "Math.PowerOfTwo";

    check(Math::isPowerOfTwo(1), T, "isPowerOfTwo 1");
    check(Math::isPowerOfTwo(2), T, "isPowerOfTwo 2");
    check(Math::isPowerOfTwo(8), T, "isPowerOfTwo 8");
    check(Math::isPowerOfTwo(1024), T, "isPowerOfTwo 1024");
    check(!Math::isPowerOfTwo(0), T, "isPowerOfTwo 0");
    check(!Math::isPowerOfTwo(3), T, "isPowerOfTwo 3");
    check(!Math::isPowerOfTwo(6), T, "isPowerOfTwo 6");
    check(!Math::isPowerOfTwo(-4), T, "isPowerOfTwo negativo");
    check(Math::isPowerOfTwo(std::int64_t(1) << 40), T, "isPowerOfTwo int64 grande");

    check(Math::nextPowerOfTwo(5) == 8, T, "nextPowerOfTwo 5");
    check(Math::nextPowerOfTwo(8) == 8, T, "nextPowerOfTwo 8");
    check(Math::nextPowerOfTwo(9) == 16, T, "nextPowerOfTwo 9");
    check(Math::nextPowerOfTwo(0) == 1, T, "nextPowerOfTwo 0");
    check(Math::nextPowerOfTwo(1) == 1, T, "nextPowerOfTwo 1");

    check(Math::closestPowerOfTwo(5) == 4, T, "closestPowerOfTwo 5");
    check(Math::closestPowerOfTwo(6) == 8, T, "closestPowerOfTwo 6");
    check(Math::closestPowerOfTwo(8) == 8, T, "closestPowerOfTwo 8");
}

static void testMathComparison()
{
    const char *T = "Math.Comparison";

    check(Math::approxEqual(1.0, 1.0 + 1e-10), T, "approxEqual perto");
    check(!Math::approxEqual(1.0, 1.0 + 1e-3), T, "approxEqual longe");
    check(Math::isZero(1e-12), T, "isZero");
    check(!Math::isZero(1e-3), T, "isZero falso");

    check(Math::isNaN(Math::sqrt(-1.0)), T, "isNaN");
    check(!Math::isNaN(1.0), T, "isNaN falso");
    check(Math::isInf(Math::INF), T, "isInf positivo");
    check(Math::isInf(Math::NEG_INF), T, "isInf negativo");
    check(!Math::isInf(1.0), T, "isInf falso");
    check(Math::isFinite(1.0), T, "isFinite");
    check(!Math::isFinite(Math::INF), T, "isFinite falso");
}

static void testMathNextafter()
{
    const char *T = "Math.Nextafter";

    check(Math::nextafter(1.0, 2.0) > 1.0, T, "nextafter double sobe");
    check(Math::nextafter(1.0, 0.0) < 1.0, T, "nextafter double desce");
    check(Math::nextafter(1.0, 1.0) == 1.0, T, "nextafter igual");
    check(Math::nextafter(0.0, 1.0) > 0.0, T, "nextafter zero positivo");
    check(Math::nextafter(0.0, -1.0) < 0.0, T, "nextafter zero negativo");

    check(Math::nextafter(5, 10) == 6, T, "nextafter int sobe");
    check(Math::nextafter(5, 0) == 4, T, "nextafter int desce");
    check(Math::nextafter(5, 5) == 5, T, "nextafter int igual");

    check(Math::nextafter(std::int64_t(5), std::int64_t(10)) == 6, T, "nextafter int64 sobe");
    check(Math::nextafter(std::int64_t(5), std::int64_t(0)) == 4, T, "nextafter int64 desce");
}

static void testMathRandom()
{
    const char *T = "Math.Random";

    std::uint64_t s1 = 42;
    std::uint64_t s2 = 42;
    bool det = true;
    for (int i = 0; i < 100; ++i)
    {
        int a = Math::random(s1);
        int b = Math::random(s2);
        if (a != b)
            det = false;
    }
    check(det, T, "random(seed) determinístico 100x");

    std::uint64_t r1 = 42;
    std::uint64_t r2 = 42;
    bool detR = true;
    for (int i = 0; i < 100; ++i)
    {
        int a = Math::randomRange(r1, 1, 100);
        int b = Math::randomRange(r2, 1, 100);
        if (a != b)
            detR = false;
    }
    check(detR, T, "randomRange(seed) determinístico 100x");

    std::uint64_t s = 12345;
    int count0 = 0, count1 = 0;
    for (int i = 0; i < 10000; ++i)
    {
        if (Math::random(s) == 0)
            count0++;
        else
            count1++;
    }
    check(count0 > 4000 && count1 > 4000, T, "random distribuição ~50%");

    std::uint64_t sr = 999;
    int hist[6] = {0};
    for (int i = 0; i < 60000; ++i)
    {
        int r = Math::randomRange(sr, 1, 6);
        if (r >= 1 && r <= 6)
            hist[r - 1]++;
    }
    bool ok = true;
    for (int i = 0; i < 6; ++i)
    {
        if (hist[i] < 9000 || hist[i] > 11000)
            ok = false;
    }
    check(ok, T, "randomRange distribuição ~uniforme [1,6]");

    std::uint64_t s3 = 1;
    check(Math::randomRange(s3, 5, 5) == 5, T, "randomRange min==max");

    std::uint64_t s4 = 1;
    bool negOk = true;
    for (int i = 0; i < 1000; ++i)
    {
        int r = Math::randomRange(s4, -10, -1);
        if (r < -10 || r > -1)
            negOk = false;
    }
    check(negOk, T, "randomRange negativo");

    std::uint64_t s5 = 1;
    bool bigOk = true;
    for (int i = 0; i < 1000; ++i)
    {
        int r = Math::randomRange(s5, 0, 1000000);
        if (r < 0 || r > 1000000)
            bigOk = false;
    }
    check(bigOk, T, "randomRange grande");

    int c = Math::random();
    check(c == 0 || c == 1, T, "random() clock");
    int d = Math::randomRange(1, 100);
    check(d >= 1 && d <= 100, T, "randomRange() clock");
}

// ============================================================
// VECTOR2
// ============================================================

static void testVector2()
{
    const char *T = "Vector2";

    Vector2 a{3.0, 4.0};
    Vector2 b{1.0, 2.0};

    check(approx(Vector2::length(a), 5.0), T, "length 3-4-5");
    check(approx(Vector2::lengthSquared(a), 25.0), T, "lengthSquared");
    check(approx(Vector2::dot(a, b), 11.0), T, "dot");
    check(approx(Vector2::cross(a, b), 2.0), T, "cross");
    check(approx(Vector2::dot(a, a), Vector2::lengthSquared(a)), T, "dot(a,a) = lengthSquared");

    Vector2 n = Vector2::normalize(a);
    check(approx(n.x, 0.6) && approx(n.y, 0.8), T, "normalize");
    check(approx(Vector2::length(n), 1.0), T, "normalize unitário");

    Vector2 zero{0.0, 0.0};
    Vector2 nz = Vector2::normalize(zero);
    check(approx(nz.x, 0.0) && approx(nz.y, 0.0), T, "normalize zero");

    Vector2 s = a.sum(b);
    check(approx(s.x, 4.0) && approx(s.y, 6.0), T, "sum");
    Vector2 sb = Vector2::sub(a, b);
    check(approx(sb.x, 2.0) && approx(sb.y, 2.0), T, "sub");
    Vector2 m = Vector2::mul(a, 2.0);
    check(approx(m.x, 6.0) && approx(m.y, 8.0), T, "mul");
    Vector2 d = Vector2::div(a, 2.0);
    check(approx(d.x, 1.5) && approx(d.y, 2.0), T, "div");
    Vector2 ng = Vector2::neg(a);
    check(approx(ng.x, -3.0) && approx(ng.y, -4.0), T, "neg");

    Vector2 p = Vector2::perp(a);
    check(approx(p.x, -4.0) && approx(p.y, 3.0), T, "perp");
    check(approx(Vector2::dot(a, p), 0.0), T, "perp ortogonal");
    check(approx(Vector2::length(p), Vector2::length(a)), T, "perp preserva comprimento");

    Vector2 l = Vector2::lerp(a, b, 0.5);
    check(approx(l.x, 2.0) && approx(l.y, 3.0), T, "lerp 0.5");
    check(approx(Vector2::lerp(a, b, 0.0).x, a.x), T, "lerp 0");
    check(approx(Vector2::lerp(a, b, 1.0).x, b.x), T, "lerp 1");

    Vector2 r = Vector2::rotate(Vector2::unitX(), Math::HALF_PI);
    check(approx(r.x, 0.0) && approx(r.y, 1.0), T, "rotate 90°");
    Vector2 r2 = Vector2::rotate(Vector2::unitX(), Math::PI);
    check(approx(r2.x, -1.0) && approx(r2.y, 0.0), T, "rotate 180°");

    Vector2 mn = Vector2::min(a, b);
    check(approx(mn.x, 1.0) && approx(mn.y, 2.0), T, "min");
    Vector2 mx = Vector2::max(a, b);
    check(approx(mx.x, 3.0) && approx(mx.y, 4.0), T, "max");
    Vector2 cl = Vector2::clamp(a, Vector2{0.0, 0.0}, Vector2{2.0, 3.0});
    check(approx(cl.x, 2.0) && approx(cl.y, 3.0), T, "clamp");

    check(approx(Vector2::distance(a, b), Math::sqrt(8.0)), T, "distance");
    check(approx(Vector2::distance(a, a), 0.0), T, "distance mesmo");

    check(approx((a + b).x, 4.0), T, "operator+");
    check(approx((a - b).x, 2.0), T, "operator-");
    check(approx((a * 2.0).x, 6.0), T, "operator*");
    check(approx((a / 2.0).x, 1.5), T, "operator/");
    check(approx((-a).x, -3.0), T, "operator- unário");
    Vector2 acc = a;
    acc += b;
    check(approx(acc.x, 4.0), T, "operator+=");
    acc -= b;
    check(approx(acc.x, 3.0), T, "operator-=");
    acc *= 2.0;
    check(approx(acc.x, 6.0), T, "operator*=");
    acc /= 2.0;
    check(approx(acc.x, 3.0), T, "operator/=");

    check(a == Vector2{3.0, 4.0}, T, "operator==");
    check(a != b, T, "operator!=");

    check(approx(Vector2::zero().x, 0.0), T, "zero");
    check(approx(Vector2::one().x, 1.0), T, "one");
    check(approx(Vector2::unitX().x, 1.0), T, "unitX");
    check(approx(Vector2::unitY().y, 1.0), T, "unitY");
}

// ============================================================
// VECTOR3
// ============================================================

static void testVector3()
{
    const char *T = "Vector3";

    Vector3 a{1.0, 2.0, 3.0};
    Vector3 b{4.0, 5.0, 6.0};

    check(approx(Vector3::dot(a, b), 32.0), T, "dot");
    check(approx(Vector3::length(Vector3{0.0, 3.0, 4.0}), 5.0), T, "length 3-4-5");
    check(approx(Vector3::lengthSquared(a), 14.0), T, "lengthSquared");

    Vector3 c = Vector3::cross(Vector3::unitX(), Vector3::unitY());
    check(approx(c.x, 0.0) && approx(c.y, 0.0) && approx(c.z, 1.0), T, "cross X×Y=Z");

    Vector3 cx = Vector3::cross(Vector3::unitY(), Vector3::unitX());
    check(approx(cx.z, -1.0), T, "cross Y×X=-Z");

    check(approx(Vector3::dot(a, Vector3::cross(a, b)), 0.0), T, "a · (a × b) = 0");
    check(approx(Vector3::dot(b, Vector3::cross(a, b)), 0.0), T, "b · (a × b) = 0");

    Vector3 crossSelf = Vector3::cross(a, a);
    check(approx(crossSelf.x, 0.0) && approx(crossSelf.y, 0.0) && approx(crossSelf.z, 0.0), T, "a × a = 0");

    Vector3 n = Vector3::normalize(Vector3{0.0, 3.0, 4.0});
    check(approx(n.y, 0.6) && approx(n.z, 0.8), T, "normalize");
    check(approx(Vector3::length(n), 1.0), T, "normalize unitário");

    Vector3 s = a.sum(b);
    check(approx(s.x, 5.0) && approx(s.z, 9.0), T, "sum");

    Vector3 l = Vector3::lerp(a, b, 0.5);
    check(approx(l.x, 2.5) && approx(l.y, 3.5) && approx(l.z, 4.5), T, "lerp");

    Vector3 r = Vector3::reflect(Vector3{1.0, -1.0, 0.0}, Vector3{0.0, 1.0, 0.0});
    check(approx(r.x, 1.0) && approx(r.y, 1.0) && approx(r.z, 0.0), T, "reflect");

    Vector3 ref = Vector3::refract(Vector3{1.0, -1.0, 0.0}, Vector3{0.0, 1.0, 0.0}, 1.0);
    check(approx(ref.x, 1.0) && approx(ref.y, -1.0) && approx(ref.z, 0.0), T, "refract eta=1");

    check(approx(Vector3::distance(a, b), Math::sqrt(27.0)), T, "distance");

    check(approx((a + b).x, 5.0), T, "operator+");
    check(approx((a - b).x, -3.0), T, "operator-");
    check(approx((a * 2.0).x, 2.0), T, "operator*");
    check(approx((a / 2.0).x, 0.5), T, "operator/");
    check(approx((-a).x, -1.0), T, "operator- unário");

    check(a == Vector3{1.0, 2.0, 3.0}, T, "operator==");
    check(a != b, T, "operator!=");

    check(approx(Vector3::unitZ().z, 1.0), T, "unitZ");
}

// ============================================================
// VECTOR4
// ============================================================

static void testVector4()
{
    const char *T = "Vector4";

    Vector4 a{1.0, 2.0, 3.0, 4.0};
    Vector4 b{5.0, 6.0, 7.0, 8.0};

    check(approx(Vector4::dot(a, b), 70.0), T, "dot");
    check(approx(Vector4::length(Vector4{0.0, 0.0, 3.0, 4.0}), 5.0), T, "length");
    check(approx(Vector4::lengthSquared(a), 30.0), T, "lengthSquared");

    Vector4 n = Vector4::normalize(Vector4{0.0, 0.0, 3.0, 4.0});
    check(approx(n.z, 0.6) && approx(n.w, 0.8), T, "normalize");
    check(approx(Vector4::length(n), 1.0), T, "normalize unitário");

    Vector4 s = a.sum(b);
    check(approx(s.x, 6.0) && approx(s.w, 12.0), T, "sum");

    Vector4 l = Vector4::lerp(a, b, 0.5);
    check(approx(l.x, 3.0) && approx(l.w, 6.0), T, "lerp");

    check(approx(Vector4::distance(a, b), Math::sqrt(64.0)), T, "distance");

    check(approx(Vector4::unitW().w, 1.0), T, "unitW");
    check(approx(Vector4::unitX().x, 1.0), T, "unitX");
}

// ============================================================
// MATRIX2
// ============================================================

static void testMatrix2()
{
    const char *T = "Matrix2";

    Matrix2 a{1.0, 2.0, 3.0, 4.0};
    Matrix2 b{5.0, 6.0, 7.0, 8.0};

    check(approx(Matrix2::determinant(a), -2.0), T, "determinant");
    check(approx(Matrix2::trace(a), 5.0), T, "trace");

    Matrix2 m = Matrix2::mul(a, b);
    check(approx(m.m00, 23.0) && approx(m.m01, 34.0) && approx(m.m10, 31.0) && approx(m.m11, 46.0), T, "mul column-major");

    Matrix2 inv = Matrix2::inverse(a);
    Matrix2 id = Matrix2::mul(a, inv);
    check(approx(id.m00, 1.0) && approx(id.m01, 0.0) && approx(id.m10, 0.0) && approx(id.m11, 1.0), T, "inverse");

    Matrix2 t = Matrix2::transpose(a);
    check(approx(t.m00, 1.0) && approx(t.m01, 3.0) && approx(t.m10, 2.0) && approx(t.m11, 4.0), T, "transpose");

    Matrix2 ident = Matrix2::identity();
    check(approx(ident.m00, 1.0) && approx(ident.m11, 1.0) && approx(ident.m01, 0.0) && approx(ident.m10, 0.0), T, "identity");

    Matrix2 z = Matrix2::zero();
    check(approx(z.m00, 0.0) && approx(z.m11, 0.0), T, "zero");

    Matrix2 rz = Matrix2::rotate(Math::HALF_PI);
    Vector2 rv = Matrix2::mul(rz, Vector2{1.0, 0.0});
    check(approx(rv.x, 0.0) && approx(rv.y, 1.0), T, "rotate 90° column-major");

    Matrix2 sc = Matrix2::scale(2.0, 3.0);
    Vector2 sv = Matrix2::mul(sc, Vector2{1.0, 1.0});
    check(approx(sv.x, 2.0) && approx(sv.y, 3.0), T, "scale");

    double *arr = Matrix2::toArray(a);
    check(approx(arr[0], 1.0) && approx(arr[1], 3.0) && approx(arr[2], 2.0) && approx(arr[3], 4.0), T, "toArray column-major");
    delete[] arr;

    Matrix2 ai = Matrix2::mul(a, Matrix2::identity());
    check(approx(ai.m00, a.m00) && approx(ai.m11, a.m11), T, "A * I = A");

    Matrix2 tt = Matrix2::transpose(Matrix2::transpose(a));
    check(approx(tt.m00, a.m00) && approx(tt.m01, a.m01), T, "transpose² = A");

    check(approx((a + b).m00, 6.0), T, "operator+");
    check(approx((a - b).m00, -4.0), T, "operator-");
    check(approx((a * b).m00, 23.0), T, "operator*");
    check(approx((a * 2.0).m00, 2.0), T, "operator* escalar");
    Matrix2 acc = a;
    acc += b;
    check(approx(acc.m00, 6.0), T, "operator+=");
}

// ============================================================
// MATRIX3 — Homogêneo 2D + Álgebra 3D
// ============================================================

static void testMatrix3()
{
    const char *T = "Matrix3";

    // Identity
    Matrix3 i = Matrix3::identity();
    check(approx(i.m00, 1.0) && approx(i.m11, 1.0) && approx(i.m22, 1.0), T, "identity");

    // Translate
    Matrix3 t = Matrix3::translate(10.0, 20.0);
    check(approx(t.m02, 10.0) && approx(t.m12, 20.0), T, "translate column-major");
    check(approx(t.m20, 0.0) && approx(t.m21, 0.0) && approx(t.m22, 1.0), T, "translate última linha");

    // Translate com Vector2
    Matrix3 tv = Matrix3::translate(Vector2{5.0, 7.0});
    check(approx(tv.m02, 5.0) && approx(tv.m12, 7.0), T, "translate Vector2");

    // Aplicar translate a ponto 2D
    Vector2 p{1.0, 2.0};
    Vector2 pt = Matrix3::mul(t, p);
    check(approx(pt.x, 11.0) && approx(pt.y, 22.0), T, "translate aplicado a ponto");

    // Origem vai para translação
    Vector2 o{0.0, 0.0};
    Vector2 ot = Matrix3::mul(t, o);
    check(approx(ot.x, 10.0) && approx(ot.y, 20.0), T, "origem → translação");

    // Rotate 2D (Z)
    Matrix3 rz = Matrix3::rotateZ(Math::HALF_PI);
    Vector2 rx = Matrix3::mul(rz, Vector2::unitX());
    check(approx(rx.x, 0.0) && approx(rx.y, 1.0), T, "rotateZ X→Y");

    Vector2 ry = Matrix3::mul(rz, Vector2::unitY());
    check(approx(ry.x, -1.0) && approx(ry.y, 0.0), T, "rotateZ Y→-X");

    // Scale 2D
    Matrix3 s = Matrix3::scale(2.0, 3.0);
    Vector2 sv = Matrix3::mul(s, Vector2{1.0, 1.0});
    check(approx(sv.x, 2.0) && approx(sv.y, 3.0), T, "scale 2D");

    // Scale uniforme 2D
    Matrix3 su = Matrix3::scale(2.0);
    Vector2 suv = Matrix3::mul(su, Vector2{1.0, 1.0});
    check(approx(suv.x, 2.0) && approx(suv.y, 2.0), T, "scale uniforme 2D");

    // Scale com Vector2
    Matrix3 sv2 = Matrix3::scale(Vector2{3.0, 4.0});
    Vector2 sv2v = Matrix3::mul(sv2, Vector2{1.0, 1.0});
    check(approx(sv2v.x, 3.0) && approx(sv2v.y, 4.0), T, "scale Vector2");

    // Composição T * R * S
    Matrix3 trs = Matrix3::mul(
        Matrix3::translate(10.0, 20.0),
        Matrix3::mul(
            Matrix3::rotateZ(Math::HALF_PI),
            Matrix3::scale(2.0, 2.0)));
    // Ponto local (1, 0):
    // S: (2, 0)
    // R 90°: (0, 2)
    // T: (10, 22)
    Vector2 trsResult = Matrix3::mul(trs, Vector2{1.0, 0.0});
    check(approx(trsResult.x, 10.0) && approx(trsResult.y, 22.0), T, "T*R*S local→world 2D");

    // Inverse
    Matrix3 a{2.0, 0.0, 0.0,
              0.0, 3.0, 0.0,
              0.0, 0.0, 1.0};
    Matrix3 inv = Matrix3::inverse(a);
    Matrix3 id = Matrix3::mul(a, inv);
    check(approx(id.m00, 1.0) && approx(id.m11, 1.0) && approx(id.m22, 1.0), T, "inverse = I");

    // Transpose
    Matrix3 m{1.0, 2.0, 3.0,
              4.0, 5.0, 6.0,
              7.0, 8.0, 10.0};
    Matrix3 mt = Matrix3::transpose(m);
    check(approx(mt.m01, 4.0) && approx(mt.m10, 2.0), T, "transpose");

    // Determinant
    check(approx(Matrix3::determinant(m), -3.0), T, "determinant");

    // Trace
    check(approx(Matrix3::trace(m), 16.0), T, "trace");

    // toArray column-major
    double *arr = Matrix3::toArray(m);
    check(approx(arr[0], 1.0) && approx(arr[1], 4.0) && approx(arr[2], 7.0), T, "toArray column-major");
    delete[] arr;

    // Translate duplo
    Matrix3 t2 = Matrix3::translate(5.0, 7.0);
    Matrix3 t2t = Matrix3::mul(t, t2);
    check(approx(t2t.m02, 15.0) && approx(t2t.m12, 27.0), T, "translate duplo");

    // Rotate 360° = identity
    Matrix3 r360 = Matrix3::rotateZ(Math::TAU);
    Vector2 r360v = Matrix3::mul(r360, Vector2{3.0, 4.0});
    check(approx(r360v.x, 3.0) && approx(r360v.y, 4.0), T, "rotate 360° = identity");

    // Scale 0 = zera
    Matrix3 szero = Matrix3::scale(0.0, 0.0);
    Vector2 szerov = Matrix3::mul(szero, Vector2{5.0, 5.0});
    check(approx(szerov.x, 0.0) && approx(szerov.y, 0.0), T, "scale 0 zera");

    // Álgebra 3D — mul com Vector3
    Matrix3 rz3 = Matrix3::rotateZ(Math::HALF_PI);
    Vector3 rv3 = Matrix3::mul(rz3, Vector3::unitX());
    check(approx(rv3.x, 0.0) && approx(rv3.y, 1.0) && approx(rv3.z, 0.0), T, "mul(Vector3) álgebra 3D");

    Matrix3 rx3 = Matrix3::rotateX(Math::HALF_PI);
    Vector3 rvx3 = Matrix3::mul(rx3, Vector3::unitY());
    check(approx(rvx3.x, 0.0) && approx(rvx3.y, 0.0) && approx(rvx3.z, 1.0), T, "rotateX Y→Z");

    Matrix3 ry3 = Matrix3::rotateY(Math::HALF_PI);
    Vector3 rvy3 = Matrix3::mul(ry3, Vector3::unitZ());
    check(approx(rvy3.x, 1.0) && approx(rvy3.y, 0.0) && approx(rvy3.z, 0.0), T, "rotateY Z→X");

    // Operadores
    check(approx((t + t2).m02, 15.0), T, "operator+");
    check(approx((t - t2).m02, 5.0), T, "operator-");
    Matrix3 acc = t;
    acc += t2;
    check(approx(acc.m02, 15.0), T, "operator+=");
    acc -= t2;
    check(approx(acc.m02, 10.0), T, "operator-=");

    // Vector2 mul
    Vector2 v2 = t * p;
    check(approx(v2.x, 11.0) && approx(v2.y, 22.0), T, "operator*(Vector2)");
}

// ============================================================
// MATRIX4 — Homogêneo 3D
// ============================================================

static void testMatrix4()
{
    const char *T = "Matrix4";

    Matrix4 i = Matrix4::identity();
    check(approx(i.m00, 1.0) && approx(i.m33, 1.0), T, "identity");

    Matrix4 t = Matrix4::translate(1.0, 2.0, 3.0);
    check(approx(t.m03, 1.0) && approx(t.m13, 2.0) && approx(t.m23, 3.0), T, "translate column-major");

    Matrix4 tv = Matrix4::translate(Vector3{4.0, 5.0, 6.0});
    check(approx(tv.m03, 4.0) && approx(tv.m13, 5.0) && approx(tv.m23, 6.0), T, "translate Vector3");

    double *arr = Matrix4::toArray(t);
    check(approx(arr[12], 1.0) && approx(arr[13], 2.0) && approx(arr[14], 3.0), T, "toArray column-major");
    delete[] arr;

    Matrix4 persp = Matrix4::perspective(Math::radians(60.0), 16.0 / 9.0, 0.1, 100.0);
    check(persp.m23 != 0.0, T, "perspective m23 ≠ 0");
    check(persp.m32 == -1.0, T, "perspective m32 = -1");

    Matrix4 view = Matrix4::lookAt(Vector3{0.0, 0.0, 5.0}, Vector3{0.0, 0.0, 0.0}, Vector3{0.0, 1.0, 0.0});
    check(approx(view.m23, -5.0), T, "lookAt m23 = -5");

    Matrix4 rz = Matrix4::rotateZ(Math::HALF_PI);
    Vector4 rv = Matrix4::mul(rz, Vector4{1.0, 0.0, 0.0, 1.0});
    check(approx(rv.x, 0.0) && approx(rv.y, 1.0), T, "rotateZ X→Y");

    Matrix4 rx = Matrix4::rotateX(Math::HALF_PI);
    Vector4 rvx = Matrix4::mul(rx, Vector4{0.0, 1.0, 0.0, 1.0});
    check(approx(rvx.y, 0.0) && approx(rvx.z, 1.0), T, "rotateX Y→Z");

    Matrix4 ry = Matrix4::rotateY(Math::HALF_PI);
    Vector4 rvy = Matrix4::mul(ry, Vector4{0.0, 0.0, 1.0, 1.0});
    check(approx(rvy.x, 1.0) && approx(rvy.z, 0.0), T, "rotateY Z→X");

    Matrix4 ra = Matrix4::rotate(Math::HALF_PI, Vector3::unitZ());
    Vector4 rva = Matrix4::mul(ra, Vector4{1.0, 0.0, 0.0, 1.0});
    check(approx(rva.x, 0.0) && approx(rva.y, 1.0), T, "rotate eixo Z");

    Matrix4 m{2.0, 0.0, 0.0, 0.0,
              0.0, 3.0, 0.0, 0.0,
              0.0, 0.0, 4.0, 0.0,
              0.0, 0.0, 0.0, 5.0};

    check(approx(Matrix4::trace(m), 14.0), T, "trace");

    Matrix4 inv = Matrix4::inverse(m);
    Matrix4 prod = Matrix4::mul(m, inv);
    check(approx(prod.m00, 1.0) && approx(prod.m01, 0.0) && approx(prod.m11, 1.0) && approx(prod.m22, 1.0) && approx(prod.m33, 1.0), T, "inverse = I");

    Matrix4 tr = Matrix4::translate(1.0, 2.0, 3.0);
    Matrix4 trInv = Matrix4::inverse(tr);
    Matrix4 trProd = Matrix4::mul(tr, trInv);
    check(approx(trProd.m00, 1.0) && approx(trProd.m33, 1.0) && approx(trProd.m03, 0.0) && approx(trProd.m13, 0.0), T, "inverse translate");

    Matrix4 mt = Matrix4::transpose(m);
    check(approx(mt.m00, 2.0) && approx(mt.m33, 5.0), T, "transpose diagonal");

    Matrix4 mtt = Matrix4::transpose(Matrix4::transpose(m));
    check(approx(mtt.m00, m.m00) && approx(mtt.m33, m.m33), T, "transpose² = A");

    Matrix4 ai = Matrix4::mul(m, Matrix4::identity());
    check(approx(ai.m00, 2.0) && approx(ai.m33, 5.0), T, "A * I = A");

    Matrix4 t2 = Matrix4::mul(t, t);
    check(approx(t2.m03, 2.0) && approx(t2.m13, 4.0) && approx(t2.m23, 6.0), T, "translate duplo");

    Matrix4 s = Matrix4::scale(2.0);
    Matrix4 s2 = Matrix4::mul(s, s);
    check(approx(s2.m00, 4.0) && approx(s2.m11, 4.0) && approx(s2.m22, 4.0), T, "scale duplo");

    // Scale com Vector3
    Matrix4 sv3 = Matrix4::scale(Vector3{2.0, 3.0, 4.0});
    check(approx(sv3.m00, 2.0) && approx(sv3.m11, 3.0) && approx(sv3.m22, 4.0), T, "scale Vector3");
}

// ============================================================
// QUATERNION
// ============================================================

static void testQuaternion()
{
    const char *T = "Quaternion";

    Quaternion id = Quaternion::identity();
    check(approx(id.w, 1.0) && approx(id.x, 0.0) && approx(id.y, 0.0) && approx(id.z, 0.0), T, "identity");

    Quaternion qz = Quaternion::fromAxisAngle(Vector3::unitZ(), Math::HALF_PI);
    check(approx(qz.w, Math::SQRT_HALF) && approx(qz.z, Math::SQRT_HALF), T, "fromAxisAngle Z 90°");

    Vector3 rv = Quaternion::rotate(qz, Vector3::unitX());
    check(approx(rv.x, 0.0) && approx(rv.y, 1.0) && approx(rv.z, 0.0), T, "rotate X→Y");

    Quaternion qc = Quaternion::conjugate(qz);
    Quaternion prod = Quaternion::mul(qz, qc);
    check(approx(prod.w, 1.0) && approx(prod.x, 0.0) && approx(prod.y, 0.0) && approx(prod.z, 0.0), T, "conjugate * q = identity");

    Quaternion qi = Quaternion::inverse(qz);
    Quaternion prod2 = Quaternion::mul(qz, qi);
    check(approx(prod2.w, 1.0), T, "inverse * q = identity");

    Quaternion qn = Quaternion::normalize(Quaternion{2.0, 0.0, 0.0, 0.0});
    check(approx(qn.length(), 1.0), T, "normalize unitário");

    Quaternion qa = Quaternion::identity();
    Quaternion qb = Quaternion::fromAxisAngle(Vector3::unitZ(), Math::HALF_PI);
    Quaternion qs = Quaternion::slerp(qa, qb, 0.5);
    check(approx(qs.length(), 1.0), T, "slerp unitário");

    Quaternion ql = Quaternion::lerp(qa, qb, 0.5);
    check(approx(ql.length(), 1.0), T, "lerp unitário");

    Quaternion q180 = Quaternion::fromAxisAngle(Vector3::unitZ(), Math::PI);
    Vector3 r180 = Quaternion::rotate(q180, Vector3::unitX());
    check(approx(r180.x, -1.0) && approx(r180.y, 0.0), T, "rotate 180°");

    Matrix3 m3 = Quaternion::toMatrix3(qz);
    check(approx(m3.m00, 0.0) && approx(m3.m01, -1.0) && approx(m3.m10, 1.0), T, "toMatrix3 column-major");

    Matrix4 m4 = Quaternion::toMatrix4(qz);
    check(approx(m4.m00, 0.0) && approx(m4.m01, -1.0) && approx(m4.m10, 1.0), T, "toMatrix4 column-major");

    Quaternion qrt = Quaternion::fromMatrix3(m3);
    check(approx(Math::abs(qrt.z), Math::abs(qz.z)), T, "fromMatrix3 roundtrip");

    Quaternion qrt4 = Quaternion::fromMatrix4(m4);
    check(approx(Math::abs(qrt4.z), Math::abs(qz.z)), T, "fromMatrix4 roundtrip");

    Matrix4 m4v = Matrix4::rotateZ(Math::HALF_PI);
    Vector4 mv = Matrix4::mul(m4v, Vector4{1.0, 0.0, 0.0, 1.0});
    Vector3 qv = Quaternion::rotate(qz, Vector3::unitX());
    check(approx(mv.x, qv.x) && approx(mv.y, qv.y) && approx(mv.z, qv.z), T, "quat vs matrix rotate");

    check(approx(Quaternion::dot(qz, qz), 1.0), T, "dot unitário = 1");
    check(approx(Quaternion::angle(id), 0.0), T, "angle identity");

    Quaternion qe = Quaternion::fromEuler(0.0, Math::HALF_PI, 0.0);
    check(approx(qe.length(), 1.0), T, "fromEuler unitário");

    Quaternion q1 = Quaternion::fromAxisAngle(Vector3::unitZ(), Math::HALF_PI);
    Quaternion q2 = Quaternion::fromAxisAngle(Vector3::unitZ(), Math::HALF_PI);
    Quaternion qq = Quaternion::mul(q1, q2);
    Vector3 vqq = Quaternion::rotate(qq, Vector3::unitX());
    check(approx(vqq.x, -1.0) && approx(vqq.y, 0.0), T, "composição 90°+90° = 180°");
}

// ============================================================
// ENGINE 3D
// ============================================================

static void testEngine3DMVP()
{
    const char *T = "Engine3D.MVP";

    Vector3 cameraPos{0.0, 0.0, 5.0};
    Vector3 target{0.0, 0.0, 0.0};
    Vector3 up{0.0, 1.0, 0.0};

    Matrix4 view = Matrix4::lookAt(cameraPos, target, up);
    Matrix4 proj = Matrix4::perspective(Math::radians(60.0), 16.0 / 9.0, 0.1, 100.0);

    Matrix4 model = Matrix4::identity();
    Matrix4 mvp = Matrix4::mul(proj, Matrix4::mul(view, model));

    Vector4 origin = Matrix4::mul(mvp, Vector4{0.0, 0.0, 0.0, 1.0});

    double ndcX = origin.x / origin.w;
    double ndcY = origin.y / origin.w;
    check(approx(ndcX, 0.0) && approx(ndcY, 0.0), T, "origem projeta no centro");

    double ndcZ = origin.z / origin.w;
    check(ndcZ >= 0.0 && ndcZ <= 1.0, T, "origem profundidade em [0,1]");

    Matrix4 farModel = Matrix4::translate(0.0, 0.0, -10.0);
    Matrix4 farMVP = Matrix4::mul(proj, Matrix4::mul(view, farModel));
    Vector4 farOrigin = Matrix4::mul(farMVP, Vector4{0.0, 0.0, 0.0, 1.0});
    double farZ = farOrigin.z / farOrigin.w;

    Matrix4 nearModel = Matrix4::translate(0.0, 0.0, 2.0);
    Matrix4 nearMVP = Matrix4::mul(proj, Matrix4::mul(view, nearModel));
    Vector4 nearOrigin = Matrix4::mul(nearMVP, Vector4{0.0, 0.0, 0.0, 1.0});
    double nearZ = nearOrigin.z / nearOrigin.w;

    check(nearZ < farZ, T, "objeto mais perto tem Z menor");
}

static void testEngine3DModel()
{
    const char *T = "Engine3D.Model";

    Vector3 position{1.0, 2.0, 3.0};
    Quaternion rotation = Quaternion::fromAxisAngle(Vector3::unitY(), Math::HALF_PI);
    Vector3 scale{2.0, 2.0, 2.0};

    Matrix4 Tmat = Matrix4::translate(position);
    Matrix4 R = Quaternion::toMatrix4(rotation);
    Matrix4 S = Matrix4::scale(scale);

    Matrix4 model = Matrix4::mul(Tmat, Matrix4::mul(R, S));

    Vector4 local{1.0, 0.0, 0.0, 1.0};
    Vector4 world = Matrix4::mul(model, local);

    check(approx(world.x, 1.0) && approx(world.y, 2.0) && approx(world.z, 1.0), T, "T*R*S local→world");

    Vector4 originWorld = Matrix4::mul(model, Vector4{0.0, 0.0, 0.0, 1.0});
    check(approx(originWorld.x, 1.0) && approx(originWorld.y, 2.0) && approx(originWorld.z, 3.0), T, "origem local = posição");
}

static void testEngine3DView()
{
    const char *T = "Engine3D.View";

    Vector3 eye{0.0, 0.0, 10.0};
    Vector3 target{0.0, 0.0, 0.0};
    Vector3 up{0.0, 1.0, 0.0};

    Matrix4 view = Matrix4::lookAt(eye, target, up);

    Vector4 worldOrigin{0.0, 0.0, 0.0, 1.0};
    Vector4 camOrigin = Matrix4::mul(view, worldOrigin);

    check(approx(camOrigin.x, 0.0) && approx(camOrigin.y, 0.0) && approx(camOrigin.z, -10.0), T, "origem no espaço de câmera");

    Vector4 frontPoint = Matrix4::mul(view, Vector4{0.0, 0.0, 5.0, 1.0});
    check(approx(frontPoint.z, -5.0), T, "ponto na frente da câmera");
}

static void testEngine3DProjection()
{
    const char *T = "Engine3D.Projection";

    double fov = Math::radians(90.0);
    double aspect = 1.0;
    double zNear = 1.0;
    double zFar = 100.0;

    Matrix4 proj = Matrix4::perspective(fov, aspect, zNear, zFar);

    Vector4 nearPoint{0.0, 0.0, -zNear, 1.0};
    Vector4 nearClip = Matrix4::mul(proj, nearPoint);
    double nearNDC = nearClip.z / nearClip.w;
    check(approx(nearNDC, 0.0), T, "near plane projeta em Z=0");

    Vector4 farPoint{0.0, 0.0, -zFar, 1.0};
    Vector4 farClip = Matrix4::mul(proj, farPoint);
    double farNDC = farClip.z / farClip.w;
    check(approx(farNDC, 1.0), T, "far plane projeta em Z=1");

    Vector4 midPoint{0.0, 0.0, -10.0, 1.0};
    Vector4 midClip = Matrix4::mul(proj, midPoint);
    double midNDC = midClip.z / midClip.w;
    check(midNDC > 0.0 && midNDC < 1.0, T, "ponto no meio tem Z em (0,1)");
}

static void testEngine3DLookRotation()
{
    const char *T = "Engine3D.LookRotation";

    Vector3 forward{1.0, 0.0, 0.0};
    Vector3 up{0.0, 1.0, 0.0};

    Vector3 right = Vector3::normalize(Vector3::cross(forward, up));
    Vector3 trueUp = Vector3::cross(right, forward);

    Matrix4 rot = Matrix4::identity();
    rot.m00 = right.x;
    rot.m10 = right.y;
    rot.m20 = right.z;
    rot.m01 = trueUp.x;
    rot.m11 = trueUp.y;
    rot.m21 = trueUp.z;
    rot.m02 = forward.x;
    rot.m12 = forward.y;
    rot.m22 = forward.z;

    Vector4 zLocal = Matrix4::mul(rot, Vector4{0.0, 0.0, 1.0, 0.0});
    check(approx(zLocal.x, forward.x) && approx(zLocal.y, forward.y) && approx(zLocal.z, forward.z), T, "look rotation Z = forward");

    Vector4 yLocal = Matrix4::mul(rot, Vector4{0.0, 1.0, 0.0, 0.0});
    check(approx(yLocal.x, up.x) && approx(yLocal.y, up.y) && approx(yLocal.z, up.z), T, "look rotation Y = up");

    Vector4 xLocal = Matrix4::mul(rot, Vector4{1.0, 0.0, 0.0, 0.0});
    check(approx(xLocal.x, right.x) && approx(xLocal.y, right.y) && approx(xLocal.z, right.z), T, "look rotation X = right");
}

// ============================================================
// ENGINE 2D — UI / Sprites
// ============================================================

static void testEngine2DBasic()
{
    const char *T = "Engine2D.Basic";

    Matrix3 t = Matrix3::translate(10.0, 20.0);
    Matrix3 r = Matrix3::rotateZ(Math::HALF_PI);
    Matrix3 s = Matrix3::scale(2.0, 2.0);

    Matrix3 trs = Matrix3::mul(t, Matrix3::mul(r, s));

    Vector2 result = Matrix3::mul(trs, Vector2{1.0, 0.0});
    check(approx(result.x, 10.0) && approx(result.y, 22.0), T, "T*R*S 2D");

    Vector2 origin = Matrix3::mul(trs, Vector2{0.0, 0.0});
    check(approx(origin.x, 10.0) && approx(origin.y, 20.0), T, "origem local = posição 2D");
}

static void testEngine2DUIPanel()
{
    const char *T = "Engine2D.UIPanel";

    Matrix3 panel = Matrix3::mul(
        Matrix3::translate(100.0, 50.0),
        Matrix3::scale(2.0, 2.0));

    Vector2 topLeft = Matrix3::mul(panel, Vector2{0.0, 0.0});
    check(approx(topLeft.x, 100.0) && approx(topLeft.y, 50.0), T, "canto superior esquerdo");

    Vector2 bottomRight = Matrix3::mul(panel, Vector2{50.0, 30.0});
    check(approx(bottomRight.x, 200.0) && approx(bottomRight.y, 110.0), T, "canto inferior direito");
}

static void testEngine2DAnchor()
{
    const char *T = "Engine2D.Anchor";

    Matrix3 centerPanel = Matrix3::mul(
        Matrix3::translate(100.0, 50.0),
        Matrix3::translate(-100.0, -50.0));

    Vector2 topLeft = Matrix3::mul(centerPanel, Vector2{0.0, 0.0});
    check(approx(topLeft.x, 0.0) && approx(topLeft.y, 0.0), T, "anchor centro → canto em (0,0)");

    Vector2 bottomRight = Matrix3::mul(centerPanel, Vector2{200.0, 100.0});
    check(approx(bottomRight.x, 200.0) && approx(bottomRight.y, 100.0), T, "anchor centro → canto inferior");
}

static void testEngine2DHitTest()
{
    const char *T = "Engine2D.HitTest";

    Vector2 rectPos{10.0, 20.0};
    Vector2 rectSize{100.0, 50.0};

    Vector2 inside{50.0, 40.0};
    bool inX = inside.x >= rectPos.x && inside.x <= rectPos.x + rectSize.x;
    bool inY = inside.y >= rectPos.y && inside.y <= rectPos.y + rectSize.y;
    check(inX && inY, T, "ponto dentro do rect");

    Vector2 outsideLeft{5.0, 40.0};
    inX = outsideLeft.x >= rectPos.x && outsideLeft.x <= rectPos.x + rectSize.x;
    inY = outsideLeft.y >= rectPos.y && outsideLeft.y <= rectPos.y + rectSize.y;
    check(!(inX && inY), T, "ponto fora à esquerda");

    Vector2 outsideTop{50.0, 10.0};
    inX = outsideTop.x >= rectPos.x && outsideTop.x <= rectPos.x + rectSize.x;
    inY = outsideTop.y >= rectPos.y && outsideTop.y <= rectPos.y + rectSize.y;
    check(!(inX && inY), T, "ponto fora acima");

    Vector2 edge{10.0, 20.0};
    inX = edge.x >= rectPos.x && edge.x <= rectPos.x + rectSize.x;
    inY = edge.y >= rectPos.y && edge.y <= rectPos.y + rectSize.y;
    check(inX && inY, T, "ponto na borda");
}

static void testEngine2DWorldToScreen()
{
    const char *T = "Engine2D.WorldToScreen";

    Matrix3 camera = Matrix3::mul(
        Matrix3::scale(2.0, 2.0),
        Matrix3::translate(-50.0, -50.0));

    Vector2 screenCenter = Matrix3::mul(camera, Vector2{50.0, 50.0});
    check(approx(screenCenter.x, 0.0) && approx(screenCenter.y, 0.0), T, "centro do mundo → origem da tela");

    Vector2 screenRight = Matrix3::mul(camera, Vector2{100.0, 50.0});
    check(approx(screenRight.x, 100.0) && approx(screenRight.y, 0.0), T, "ponto à direita");
}

static void testEngine2DScreenToWorld()
{
    const char *T = "Engine2D.ScreenToWorld";

    Matrix3 camera = Matrix3::mul(
        Matrix3::scale(2.0, 2.0),
        Matrix3::translate(-50.0, -50.0));

    Matrix3 invCamera = Matrix3::inverse(camera);

    Vector2 worldCenter = Matrix3::mul(invCamera, Vector2{0.0, 0.0});
    check(approx(worldCenter.x, 50.0) && approx(worldCenter.y, 50.0), T, "origem da tela → centro do mundo");

    Vector2 worldRight = Matrix3::mul(invCamera, Vector2{100.0, 0.0});
    check(approx(worldRight.x, 100.0) && approx(worldRight.y, 50.0), T, "screen à direita → world");
}

static void testEngine2DSprite()
{
    const char *T = "Engine2D.Sprite";

    Vector2 spritePos{50.0, 50.0};
    Vector2 spriteSize{32.0, 32.0};
    double spriteRot = Math::radians(45.0);

    Matrix3 sprite = Matrix3::mul(
        Matrix3::translate(spritePos.x, spritePos.y),
        Matrix3::mul(
            Matrix3::rotateZ(spriteRot),
            Matrix3::scale(spriteSize.x / 2.0, spriteSize.y / 2.0)));

    Vector2 center = Matrix3::mul(sprite, Vector2{0.0, 0.0});
    check(approx(center.x, 50.0) && approx(center.y, 50.0), T, "centro do sprite");

    Vector2 topRight = Matrix3::mul(sprite, Vector2{1.0, 1.0});
    double expectedX = 50.0 + (16.0 * Math::SQRT_HALF - 16.0 * Math::SQRT_HALF);
    double expectedY = 50.0 + (16.0 * Math::SQRT_HALF + 16.0 * Math::SQRT_HALF);
    check(approx(topRight.x, expectedX, 1e-3) && approx(topRight.y, expectedY, 1e-3), T, "canto rotacionado 45°");
}

static void testEngine2DCamera()
{
    const char *T = "Engine2D.Camera";

    Matrix3 camera = Matrix3::translate(-100.0, -100.0);

    Vector2 screen = Matrix3::mul(camera, Vector2{100.0, 100.0});
    check(approx(screen.x, 0.0) && approx(screen.y, 0.0), T, "centro do mundo → origem");

    Vector2 right = Matrix3::mul(camera, Vector2{150.0, 100.0});
    check(approx(right.x, 50.0) && approx(right.y, 0.0), T, "ponto à direita");

    Matrix3 cameraZoom = Matrix3::mul(
        Matrix3::scale(2.0, 2.0),
        Matrix3::translate(-100.0, -100.0));

    Vector2 zoomed = Matrix3::mul(cameraZoom, Vector2{150.0, 100.0});
    check(approx(zoomed.x, 100.0) && approx(zoomed.y, 0.0), T, "zoom 2x dobra distância");
}

static void testEngine2DNested()
{
    const char *T = "Engine2D.Nested";

    Matrix3 parent = Matrix3::translate(100.0, 100.0);
    Matrix3 childLocal = Matrix3::translate(10.0, 20.0);
    Matrix3 childWorld = Matrix3::mul(parent, childLocal);

    Vector2 world = Matrix3::mul(childWorld, Vector2{0.0, 0.0});
    check(approx(world.x, 110.0) && approx(world.y, 120.0), T, "child world position");

    Matrix3 parentScaled = Matrix3::mul(
        Matrix3::translate(100.0, 100.0),
        Matrix3::scale(2.0, 2.0));

    Matrix3 childWorldScaled = Matrix3::mul(parentScaled, childLocal);
    Vector2 worldScaled = Matrix3::mul(childWorldScaled, Vector2{0.0, 0.0});
    check(approx(worldScaled.x, 120.0) && approx(worldScaled.y, 140.0), T, "child com parent escalado");
}

static void testEngine2DRotationAroundPoint()
{
    const char *T = "Engine2D.RotationAroundPoint";

    Vector2 pivot{5.0, 0.0};

    Matrix3 rot = Matrix3::mul(
        Matrix3::translate(pivot.x, pivot.y),
        Matrix3::mul(
            Matrix3::rotateZ(Math::HALF_PI),
            Matrix3::translate(-pivot.x, -pivot.y)));

    Vector2 result = Matrix3::mul(rot, Vector2{10.0, 0.0});
    check(approx(result.x, 5.0) && approx(result.y, 5.0), T, "rotação em torno de pivot");
}

static void testEngine2DScaleAroundPoint()
{
    const char *T = "Engine2D.ScaleAroundPoint";

    Vector2 pivot{5.0, 5.0};

    Matrix3 sc = Matrix3::mul(
        Matrix3::translate(pivot.x, pivot.y),
        Matrix3::mul(
            Matrix3::scale(2.0, 2.0),
            Matrix3::translate(-pivot.x, -pivot.y)));

    Vector2 result = Matrix3::mul(sc, Vector2{10.0, 10.0});
    check(approx(result.x, 15.0) && approx(result.y, 15.0), T, "escala em torno de pivot");
}

static void testEngine2DScreenSpaceUI()
{
    const char *T = "Engine2D.ScreenSpaceUI";

    Matrix3 button = Matrix3::translate(10.0, 10.0);

    Vector2 topLeft = Matrix3::mul(button, Vector2{0.0, 0.0});
    check(approx(topLeft.x, 10.0) && approx(topLeft.y, 10.0), T, "canto do botão");

    Vector2 bottomRight = Matrix3::mul(button, Vector2{100.0, 30.0});
    check(approx(bottomRight.x, 110.0) && approx(bottomRight.y, 40.0), T, "canto inferior direito do botão");

    Vector2 click{50.0, 25.0};
    bool inX = click.x >= 10.0 && click.x <= 110.0;
    bool inY = click.y >= 10.0 && click.y <= 40.0;
    check(inX && inY, T, "click dentro do botão");
}

static void testEngine2DSpriteRotationComposition()
{
    const char *T = "Engine2D.SpriteRotation";

    Matrix3 r45 = Matrix3::rotateZ(Math::radians(45.0));
    Matrix3 r90 = Matrix3::mul(r45, r45);

    Vector2 v{1.0, 0.0};
    Vector2 r90v = Matrix3::mul(r90, v);
    Vector2 direct90 = Matrix3::mul(Matrix3::rotateZ(Math::radians(90.0)), v);

    check(approx(r90v.x, direct90.x, 1e-9) && approx(r90v.y, direct90.y, 1e-9), T, "45° + 45° = 90°");
}

// ============================================================
// MAIN
// ============================================================

int main()
{
    std::printf("=== Testes Math ===\n");

    testMathBasic();
    testMathTrig();
    testMathRounding();
    testMathInterpolation();
    testMathAngles();
    testMathDistance();
    testMathPowerOfTwo();
    testMathComparison();
    testMathNextafter();
    testMathRandom();

    std::printf("\n=== Testes Tipos ===\n");

    testVector2();
    testVector3();
    testVector4();

    testMatrix2();
    testMatrix3();
    testMatrix4();

    testQuaternion();

    std::printf("\n=== Testes Engine 3D ===\n");

    testEngine3DMVP();
    testEngine3DModel();
    testEngine3DView();
    testEngine3DProjection();
    testEngine3DLookRotation();

    std::printf("\n=== Testes Engine 2D ===\n");

    testEngine2DBasic();
    testEngine2DUIPanel();
    testEngine2DAnchor();
    testEngine2DHitTest();
    testEngine2DWorldToScreen();
    testEngine2DScreenToWorld();
    testEngine2DSprite();
    testEngine2DCamera();
    testEngine2DNested();
    testEngine2DRotationAroundPoint();
    testEngine2DScaleAroundPoint();
    testEngine2DScreenSpaceUI();
    testEngine2DSpriteRotationComposition();

    printFails();

    std::printf("\n=== Resultado ===\n");
    std::printf("Passou: %d\n", passed);
    std::printf("Falhou: %d\n", failed);

    return failed == 0 ? 0 : 1;
}