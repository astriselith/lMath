#pragma once
#include "Math.hpp"

class Vector4 {
public:
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double w = 0.0;

    Vector4() = default;
    Vector4(double x_, double y_, double z_, double w_);

    static void _sum(const Vector4& a, const Vector4& b, Vector4& out);
    static void _sub(const Vector4& a, const Vector4& b, Vector4& out);
    static void _mul(const Vector4& a, double s, Vector4& out);
    static void _div(const Vector4& a, double s, Vector4& out);
    static void _neg(const Vector4& a, Vector4& out);
    static void _min(const Vector4& a, const Vector4& b, Vector4& out);
    static void _max(const Vector4& a, const Vector4& b, Vector4& out);
    static void _clamp(const Vector4& v, const Vector4& lo, const Vector4& hi, Vector4& out);
    static void _lerp(const Vector4& a, const Vector4& b, double t, Vector4& out);
    static void _normalize(const Vector4& v, Vector4& out);

    static void _dot(const Vector4& a, const Vector4& b, double& out);
    static void _lengthSquared(const Vector4& v, double& out);
    static void _length(const Vector4& v, double& out);
    static void _distance(const Vector4& a, const Vector4& b, double& out);
    static void _distanceSquared(const Vector4& a, const Vector4& b, double& out);

    static void _toArray(const Vector4& v, double* out);

    static Vector4 sum(const Vector4& a, const Vector4& b);
    static Vector4 sub(const Vector4& a, const Vector4& b);
    static Vector4 mul(const Vector4& a, double s);
    static Vector4 div(const Vector4& a, double s);
    static Vector4 neg(const Vector4& a);
    static Vector4 min(const Vector4& a, const Vector4& b);
    static Vector4 max(const Vector4& a, const Vector4& b);
    static Vector4 clamp(const Vector4& v, const Vector4& lo, const Vector4& hi);
    static Vector4 lerp(const Vector4& a, const Vector4& b, double t);
    static Vector4 normalize(const Vector4& v);

    static double dot(const Vector4& a, const Vector4& b);
    static double lengthSquared(const Vector4& v);
    static double length(const Vector4& v);
    static double distance(const Vector4& a, const Vector4& b);
    static double distanceSquared(const Vector4& a, const Vector4& b);

    static double* toArray(const Vector4& v);

    static Vector4 zero();
    static Vector4 one();
    static Vector4 unitX();
    static Vector4 unitY();
    static Vector4 unitZ();
    static Vector4 unitW();

    Vector4 sum(const Vector4& o) const;
    Vector4 sub(const Vector4& o) const;
    Vector4 mul(double s) const;
    Vector4 div(double s) const;
    Vector4 neg() const;
    Vector4 min(const Vector4& o) const;
    Vector4 max(const Vector4& o) const;
    Vector4 clamp(const Vector4& lo, const Vector4& hi) const;
    Vector4 lerp(const Vector4& o, double t) const;
    Vector4 normalize() const;

    double dot(const Vector4& o) const;
    double lengthSquared() const;
    double length() const;
    double distance(const Vector4& o) const;
    double distanceSquared(const Vector4& o) const;

    double* toArray() const;

    Vector4 operator+(const Vector4& o) const;
    Vector4 operator-(const Vector4& o) const;
    Vector4 operator*(double s) const;
    Vector4 operator/(double s) const;
    Vector4 operator-() const;

    Vector4& operator+=(const Vector4& o);
    Vector4& operator-=(const Vector4& o);
    Vector4& operator*=(double s);
    Vector4& operator/=(double s);

    bool operator==(const Vector4& o) const;
    bool operator!=(const Vector4& o) const;
};