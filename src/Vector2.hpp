#pragma once
#include "Math.hpp"

class Vector2 final {

    private:
    int _order = Math::Vector::DEFAULT_V2;
public:
    double x = 0.0;
    double y = 0.0;

    Vector2() = default;
    Vector2(double x_, double y_);

    static void _sum(const Vector2& a, const Vector2& b, Vector2& out);
    static void _sub(const Vector2& a, const Vector2& b, Vector2& out);
    static void _mul(const Vector2& a, double s, Vector2& out);
    static void _div(const Vector2& a, double s, Vector2& out);
    static void _neg(const Vector2& a, Vector2& out);
    static void _min(const Vector2& a, const Vector2& b, Vector2& out);
    static void _max(const Vector2& a, const Vector2& b, Vector2& out);
    static void _clamp(const Vector2& v, const Vector2& lo, const Vector2& hi, Vector2& out);
    static void _lerp(const Vector2& a, const Vector2& b, double t, Vector2& out);
    static void _normalize(const Vector2& v, Vector2& out);
    static void _perp(const Vector2& v, Vector2& out);
    static void _rotate(const Vector2& v, double radians, Vector2& out);
    static void _rotateAround(const Vector2& v, const Vector2& center, double radians, Vector2& out);
    static void _reflect(const Vector2& v, const Vector2& normal, Vector2& out);

    static void _dot(const Vector2& a, const Vector2& b, double& out);
    static void _cross(const Vector2& a, const Vector2& b, double& out);
    static void _lengthSquared(const Vector2& v, double& out);
    static void _length(const Vector2& v, double& out);
    static void _distance(const Vector2& a, const Vector2& b, double& out);
    static void _distanceSquared(const Vector2& a, const Vector2& b, double& out);
    static void _angle(const Vector2& v, double& out);
    static void _angleBetween(const Vector2& a, const Vector2& b, double& out);
    
    static void _toArray(const Vector2& v, double* arr);

    static Vector2 sum(const Vector2& a, const Vector2& b);
    static Vector2 sub(const Vector2& a, const Vector2& b);
    static Vector2 mul(const Vector2& a, double s);
    static Vector2 div(const Vector2& a, double s);
    static Vector2 neg(const Vector2& a);
    static Vector2 min(const Vector2& a, const Vector2& b);
    static Vector2 max(const Vector2& a, const Vector2& b);
    static Vector2 clamp(const Vector2& v, const Vector2& lo, const Vector2& hi);
    static Vector2 lerp(const Vector2& a, const Vector2& b, double t);
    static Vector2 normalize(const Vector2& v);
    static Vector2 perp(const Vector2& v);
    static Vector2 rotate(const Vector2& v, double radians);
    static Vector2 rotateAround(const Vector2& v, const Vector2& center, double radians);
    static Vector2 reflect(const Vector2& v, const Vector2& normal);

    static double dot(const Vector2& a, const Vector2& b);
    static double cross(const Vector2& a, const Vector2& b);
    static double lengthSquared(const Vector2& v);
    static double length(const Vector2& v);
    static double distance(const Vector2& a, const Vector2& b);
    static double distanceSquared(const Vector2& a, const Vector2& b);
    static double angle(const Vector2& v);
    static double angleBetween(const Vector2& a, const Vector2& b);

    static double* toArray(const Vector2& v);

    static Vector2 zero();
    static Vector2 one();
    static Vector2 unitX();
    static Vector2 unitY();

    Vector2 sum(const Vector2& o) const;
    Vector2 sub(const Vector2& o) const;
    Vector2 mul(double s) const;
    Vector2 div(double s) const;
    Vector2 neg() const;
    Vector2 min(const Vector2& o) const;
    Vector2 max(const Vector2& o) const;
    Vector2 clamp(const Vector2& lo, const Vector2& hi) const;
    Vector2 lerp(const Vector2& o, double t) const;
    Vector2 normalize() const;
    Vector2 perp() const;
    Vector2 rotate(double radians) const;
    Vector2 rotateAround(const Vector2& center, double radians) const;
    Vector2 reflect(const Vector2& normal) const;

    double dot(const Vector2& o) const;
    double cross(const Vector2& o) const;
    double lengthSquared() const;
    double length() const;
    double distance(const Vector2& o) const;
    double distanceSquared(const Vector2& o) const;
    double angle() const;
    double angleTo(const Vector2& o) const;

    double* toArray() const;

    Vector2 operator+(const Vector2& o) const;
    Vector2 operator-(const Vector2& o) const;
    Vector2 operator*(double s) const;
    Vector2 operator/(double s) const;
    Vector2 operator-() const;

    Vector2& operator+=(const Vector2& o);
    Vector2& operator-=(const Vector2& o);
    Vector2& operator*=(double s);
    Vector2& operator/=(double s);

    bool operator==(const Vector2& o) const;
    bool operator!=(const Vector2& o) const;
};