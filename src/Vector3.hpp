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

  static void _sum(const Vector3 &a, const Vector3 &b, Vector3 &out);
  static void _sub(const Vector3 &a, const Vector3 &b, Vector3 &out);
  static void _mul(const Vector3 &a, double s, Vector3 &out);
  static void _div(const Vector3 &a, double s, Vector3 &out);
  static void _neg(const Vector3 &a, Vector3 &out);
  static void _min(const Vector3 &a, const Vector3 &b, Vector3 &out);
  static void _max(const Vector3 &a, const Vector3 &b, Vector3 &out);
  static void _clamp(const Vector3 &v, const Vector3 &lo, const Vector3 &hi,
                     Vector3 &out);
  static void _lerp(const Vector3 &a, const Vector3 &b, double t, Vector3 &out);
  static void _normalize(const Vector3 &v, Vector3 &out);
  static void _cross(const Vector3 &a, const Vector3 &b, Vector3 &out);
  static void _reflect(const Vector3 &v, const Vector3 &normal, Vector3 &out);
  static void _refract(const Vector3 &v, const Vector3 &normal, double eta,
                       Vector3 &out);

  static void _dot(const Vector3 &a, const Vector3 &b, double &out);
  static void _lengthSquared(const Vector3 &v, double &out);
  static void _length(const Vector3 &v, double &out);
  static void _distance(const Vector3 &a, const Vector3 &b, double &out);
  static void _distanceSquared(const Vector3 &a, const Vector3 &b, double &out);

  static void _toArray(const Vector3 &v, double *out);

  static Vector3 sum(const Vector3 &a, const Vector3 &b);
  static Vector3 sub(const Vector3 &a, const Vector3 &b);
  static Vector3 mul(const Vector3 &a, double s);
  static Vector3 div(const Vector3 &a, double s);
  static Vector3 neg(const Vector3 &a);
  static Vector3 min(const Vector3 &a, const Vector3 &b);
  static Vector3 max(const Vector3 &a, const Vector3 &b);
  static Vector3 clamp(const Vector3 &v, const Vector3 &lo, const Vector3 &hi);
  static Vector3 lerp(const Vector3 &a, const Vector3 &b, double t);
  static Vector3 normalize(const Vector3 &v);
  static Vector3 cross(const Vector3 &a, const Vector3 &b);
  static Vector3 reflect(const Vector3 &v, const Vector3 &normal);
  static Vector3 refract(const Vector3 &v, const Vector3 &normal, double eta);

  static double dot(const Vector3 &a, const Vector3 &b);
  static double lengthSquared(const Vector3 &v);
  static double length(const Vector3 &v);
  static double distance(const Vector3 &a, const Vector3 &b);
  static double distanceSquared(const Vector3 &a, const Vector3 &b);

  static double *toArray(const Vector3 &v);

  static Vector3 zero();
  static Vector3 one();
  static Vector3 unitX();
  static Vector3 unitY();
  static Vector3 unitZ();

  Vector3 sum(const Vector3 &o) const { return Vector3::sum(*this, o); }
  Vector3 sub(const Vector3 &o) const { return Vector3::sub(*this, o); }
  Vector3 mul(double s) const { return Vector3::mul(*this, s); }
  Vector3 div(double s) const { return Vector3::div(*this, s); }
  Vector3 neg() const { return Vector3::neg(*this); }
  Vector3 min(const Vector3 &o) const { return Vector3::min(*this, o); }
  Vector3 max(const Vector3 &o) const { return Vector3::max(*this, o); }
  Vector3 clamp(const Vector3 &lo, const Vector3 &hi) const {
    return Vector3::clamp(*this, lo, hi);
  }
  Vector3 lerp(const Vector3 &o, double t) const {
    return Vector3::lerp(*this, o, t);
  }
  Vector3 normalize() const { return Vector3::normalize(*this); }
  Vector3 cross(const Vector3 &o) const { return Vector3::cross(*this, o); }
  Vector3 reflect(const Vector3 &normal) const {
    return Vector3::reflect(*this, normal);
  }
  Vector3 refract(const Vector3 &normal, double eta) const {
    return Vector3::refract(*this, normal, eta);
  }

  double dot(const Vector3 &o) const { return Vector3::dot(*this, o); }
  double lengthSquared() const { return Vector3::lengthSquared(*this); }
  double length() const { return Vector3::length(*this); }
  double distance(const Vector3 &o) const {
    return Vector3::distance(*this, o);
  }
  double distanceSquared(const Vector3 &o) const {
    return Vector3::distanceSquared(*this, o);
  }

  double *toArray() const { return Vector3::toArray(*this); }
  Vector3 operator+(const Vector3 &o) const;
  Vector3 operator-(const Vector3 &o) const;
  Vector3 operator*(double s) const;
  Vector3 operator/(double s) const;
  Vector3 operator-() const;

  Vector3 &operator+=(const Vector3 &o);
  Vector3 &operator-=(const Vector3 &o);
  Vector3 &operator*=(double s);
  Vector3 &operator/=(double s);

  bool operator==(const Vector3 &o) const;
  bool operator!=(const Vector3 &o) const;
};