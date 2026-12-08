#pragma once
#include "Math.hpp"

class Vector3 {
private:
    int _order = Math::Vector::DEFAULT_V3;
public:
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    Vector3() = default;
    Vector3(double x_, double y_, double z_);

    static void _sum(const Vector3& a, const Vector3& b, Vector3& out);
    static void _sub(const Vector3& a, const Vector3& b, Vector3& out);
    static void _mul(const Vector3& a, double s, Vector3& out);
    static void _div(const Vector3& a, double s, Vector3& out);
    static void _neg(const Vector3& a, Vector3& out);
    static void _min(const Vector3& a, const Vector3& b, Vector3& out);
    static void _max(const Vector3& a, const Vector3& b, Vector3& out);
    static void _clamp(const Vector3& v, const Vector3& lo, const Vector3& hi, Vector3& out);
    static void _lerp(const Vector3& a, const Vector3& b, double t, Vector3& out);
    static void _normalize(const Vector3& v, Vector3& out);
    static void _cross(const Vector3& a, const Vector3& b, Vector3& out);
    static void _reflect(const Vector3& v, const Vector3& normal, Vector3& out);
    static void _refract(const Vector3& v, const Vector3& normal, double eta, Vector3& out);

    static void _dot(const Vector3& a, const Vector3& b, double& out);
    static void _lengthSquared(const Vector3& v, double& out);
    static void _length(const Vector3& v, double& out);
    static void _distance(const Vector3& a, const Vector3& b, double& out);
    static void _distanceSquared(const Vector3& a, const Vector3& b, double& out);

    static void _toArray(const Vector3& v, double* out);

    static Vector3 sum(const Vector3& a, const Vector3& b);
    static Vector3 sub(const Vector3& a, const Vector3& b);
    static Vector3 mul(const Vector3& a, double s);
    static Vector3 div(const Vector3& a, double s);
    static Vector3 neg(const Vector3& a);
    static Vector3 min(const Vector3& a, const Vector3& b);
    static Vector3 max(const Vector3& a, const Vector3& b);
    static Vector3 clamp(const Vector3& v, const Vector3& lo, const Vector3& hi);
    static Vector3 lerp(const Vector3& a, const Vector3& b, double t);
    static Vector3 normalize(const Vector3& v);
    static Vector3 cross(const Vector3& a, const Vector3& b);
    static Vector3 reflect(const Vector3& v, const Vector3& normal);
    static Vector3 refract(const Vector3& v, const Vector3& normal, double eta);

    static double dot(const Vector3& a, const Vector3& b);
    static double lengthSquared(const Vector3& v);
    static double length(const Vector3& v);
    static double distance(const Vector3& a, const Vector3& b);
    static double distanceSquared(const Vector3& a, const Vector3& b);

    static double* toArray(const Vector3& v);

    static Vector3 zero();
    static Vector3 one();
    static Vector3 unitX();
    static Vector3 unitY();
    static Vector3 unitZ();

    Vector3 sum(const Vector3& o) const;
    Vector3 sub(const Vector3& o) const;
    Vector3 mul(double s) const;
    Vector3 div(double s) const;
    Vector3 neg() const;
    Vector3 min(const Vector3& o) const;
    Vector3 max(const Vector3& o) const;
    Vector3 clamp(const Vector3& lo, const Vector3& hi) const;
    Vector3 lerp(const Vector3& o, double t) const;
    Vector3 normalize() const;
    Vector3 cross(const Vector3& o) const;
    Vector3 reflect(const Vector3& normal) const;
    Vector3 refract(const Vector3& normal, double eta) const;

    double dot(const Vector3& o) const;
    double lengthSquared() const;
    double length() const;
    double distance(const Vector3& o) const;
    double distanceSquared(const Vector3& o) const;

    double* toArray() const;

    Vector3 operator+(const Vector3& o) const;
    Vector3 operator-(const Vector3& o) const;
    Vector3 operator*(double s) const;
    Vector3 operator/(double s) const;
    Vector3 operator-() const;

    Vector3& operator+=(const Vector3& o);
    Vector3& operator-=(const Vector3& o);
    Vector3& operator*=(double s);
    Vector3& operator/=(double s);

    bool operator==(const Vector3& o) const;
    bool operator!=(const Vector3& o) const;
};