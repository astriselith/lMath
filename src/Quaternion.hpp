#pragma once

#include "Math.hpp"
#include "Vector3.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"

class Quaternion {
private:
    int _order = Math::Vector::DEFAULT_V4;
public:
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double w = 1.0;

    Quaternion() = default;
    Quaternion(double x_, double y_, double z_, double w_);

    static void _sum(const Quaternion& a, const Quaternion& b, Quaternion& out);
    static void _sub(const Quaternion& a, const Quaternion& b, Quaternion& out);
    static void _mul(const Quaternion& a, const Quaternion& b, Quaternion& out);
    static void _mul(const Quaternion& a, double s, Quaternion& out);
    static void _div(const Quaternion& a, double s, Quaternion& out);
    static void _neg(const Quaternion& a, Quaternion& out);
    static void _conjugate(const Quaternion& q, Quaternion& out);
    static void _inverse(const Quaternion& q, Quaternion& out);
    static void _normalize(const Quaternion& q, Quaternion& out);
    static void _lerp(const Quaternion& a, const Quaternion& b, double t, Quaternion& out);
    static void _slerp(const Quaternion& a, const Quaternion& b, double t, Quaternion& out);
    static void _rotate(const Quaternion& q, const Vector3& v, Vector3& out);
    static void _identity(Quaternion& out);
    static void _fromAxisAngle(const Vector3& axis, double radians, Quaternion& out);
    static void _fromEuler(double pitch, double yaw, double roll, Quaternion& out);
    static void _fromMatrix3(const Matrix3& m, Quaternion& out);
    static void _fromMatrix4(const Matrix4& m, Quaternion& out);
    static void _toMatrix3(const Quaternion& q, Matrix3& out);
    static void _toMatrix4(const Quaternion& q, Matrix4& out);

    static void _dot(const Quaternion& a, const Quaternion& b, double& out);
    static void _lengthSquared(const Quaternion& q, double& out);
    static void _length(const Quaternion& q, double& out);
    static void _angle(const Quaternion& q, double& out);
    static void _angleBetween(const Quaternion& a, const Quaternion& b, double& out);

    static void _toArray(const Quaternion& q, double* out);

    static Quaternion sum(const Quaternion& a, const Quaternion& b);
    static Quaternion sub(const Quaternion& a, const Quaternion& b);
    static Quaternion mul(const Quaternion& a, const Quaternion& b);
    static Quaternion mul(const Quaternion& a, double s);
    static Quaternion div(const Quaternion& a, double s);
    static Quaternion neg(const Quaternion& a);
    static Quaternion conjugate(const Quaternion& q);
    static Quaternion inverse(const Quaternion& q);
    static Quaternion normalize(const Quaternion& q);
    static Quaternion lerp(const Quaternion& a, const Quaternion& b, double t);
    static Quaternion slerp(const Quaternion& a, const Quaternion& b, double t);
    static Vector3 rotate(const Quaternion& q, const Vector3& v);
    static Quaternion identity();
    static Quaternion fromAxisAngle(const Vector3& axis, double radians);
    static Quaternion fromEuler(double pitch, double yaw, double roll);
    static Quaternion fromMatrix3(const Matrix3& m);
    static Quaternion fromMatrix4(const Matrix4& m);
    static Matrix3 toMatrix3(const Quaternion& q);
    static Matrix4 toMatrix4(const Quaternion& q);

    static double dot(const Quaternion& a, const Quaternion& b);
    static double lengthSquared(const Quaternion& q);
    static double length(const Quaternion& q);
    static double angle(const Quaternion& q);
    static double angleBetween(const Quaternion& a, const Quaternion& b);

    static double* toArray(const Quaternion& q);

    Quaternion sum(const Quaternion& o) const;
    Quaternion sub(const Quaternion& o) const;
    Quaternion mul(const Quaternion& o) const;
    Quaternion mul(double s) const;
    Quaternion div(double s) const;
    Quaternion neg() const;
    Quaternion conjugate() const;
    Quaternion inverse() const;
    Quaternion normalize() const;
    Quaternion lerp(const Quaternion& o, double t) const;
    Quaternion slerp(const Quaternion& o, double t) const;
    Vector3 rotate(const Vector3& v) const;
    Matrix3 toMatrix3() const;
    Matrix4 toMatrix4() const;

    double dot(const Quaternion& o) const;
    double lengthSquared() const;
    double length() const;
    double angle() const;
    double angleTo(const Quaternion& o) const;

    double* toArray() const;

    Quaternion operator+(const Quaternion& o) const;
    Quaternion operator-(const Quaternion& o) const;
    Quaternion operator*(const Quaternion& o) const;
    Quaternion operator*(double s) const;
    Quaternion operator/(double s) const;
    Quaternion operator-() const;

    Quaternion& operator+=(const Quaternion& o);
    Quaternion& operator-=(const Quaternion& o);
    Quaternion& operator*=(const Quaternion& o);
    Quaternion& operator*=(double s);
    Quaternion& operator/=(double s);

    bool operator==(const Quaternion& o) const;
    bool operator!=(const Quaternion& o) const;
};