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

  static void _sum(const Vector2 &a, const Vector2 &b, Vector2 &out);
  static void _sub(const Vector2 &a, const Vector2 &b, Vector2 &out);
  static void _mul(const Vector2 &a, double s, Vector2 &out);
  static void _div(const Vector2 &a, double s, Vector2 &out);
  static void _neg(const Vector2 &a, Vector2 &out);
  static void _min(const Vector2 &a, const Vector2 &b, Vector2 &out);
  static void _max(const Vector2 &a, const Vector2 &b, Vector2 &out);
  static void _clamp(const Vector2 &v, const Vector2 &lo, const Vector2 &hi,
                     Vector2 &out);
  static void _lerp(const Vector2 &a, const Vector2 &b, double t, Vector2 &out);
  static void _normalize(const Vector2 &v, Vector2 &out);
  static void _perp(const Vector2 &v, Vector2 &out);
  static void _rotate(const Vector2 &v, double radians, Vector2 &out);
  static void _rotateAround(const Vector2 &v, const Vector2 &center,
                            double radians, Vector2 &out);
  static void _reflect(const Vector2 &v, const Vector2 &normal, Vector2 &out);

  static void _dot(const Vector2 &a, const Vector2 &b, double &out);
  static void _cross(const Vector2 &a, const Vector2 &b, double &out);
  static void _lengthSquared(const Vector2 &v, double &out);
  static void _length(const Vector2 &v, double &out);
  static void _distance(const Vector2 &a, const Vector2 &b, double &out);
  static void _distanceSquared(const Vector2 &a, const Vector2 &b, double &out);
  static void _angle(const Vector2 &v, double &out);
  static void _angleBetween(const Vector2 &a, const Vector2 &b, double &out);

  static void _toArray(const Vector2 &v, double *arr);

  static Vector2 sum(const Vector2 &a, const Vector2 &b);
  static Vector2 sub(const Vector2 &a, const Vector2 &b);
  static Vector2 mul(const Vector2 &a, double s);
  static Vector2 div(const Vector2 &a, double s);
  static Vector2 neg(const Vector2 &a);
  static Vector2 min(const Vector2 &a, const Vector2 &b);
  static Vector2 max(const Vector2 &a, const Vector2 &b);
  static Vector2 clamp(const Vector2 &v, const Vector2 &lo, const Vector2 &hi);
  static Vector2 lerp(const Vector2 &a, const Vector2 &b, double t);
  static Vector2 normalize(const Vector2 &v);
  static Vector2 perp(const Vector2 &v);
  static Vector2 rotate(const Vector2 &v, double radians);
  static Vector2 rotateAround(const Vector2 &v, const Vector2 &center,
                              double radians);
  static Vector2 reflect(const Vector2 &v, const Vector2 &normal);

  static double dot(const Vector2 &a, const Vector2 &b);
  static double cross(const Vector2 &a, const Vector2 &b);
  static double lengthSquared(const Vector2 &v);
  static double length(const Vector2 &v);
  static double distance(const Vector2 &a, const Vector2 &b);
  static double distanceSquared(const Vector2 &a, const Vector2 &b);
  static double angle(const Vector2 &v);
  static double angleBetween(const Vector2 &a, const Vector2 &b);

  static double *toArray(const Vector2 &v);

  static Vector2 zero();
  static Vector2 one();
  static Vector2 unitX();
  static Vector2 unitY();

  Vector2 sum(const Vector2 &o) const { return Vector2::sum(*this, o); }
  Vector2 sub(const Vector2 &o) const { return Vector2::sub(*this, o); }
  Vector2 mul(double s) const { return Vector2::mul(*this, s); }
  Vector2 div(double s) const { return Vector2::div(*this, s); }
  Vector2 neg() const { return Vector2::neg(*this); }
  Vector2 min(const Vector2 &o) const { return Vector2::min(*this, o); }
  Vector2 max(const Vector2 &o) const { return Vector2::max(*this, o); }
  Vector2 clamp(const Vector2 &lo, const Vector2 &hi) const {
    return Vector2::clamp(*this, lo, hi);
  }
  Vector2 lerp(const Vector2 &o, double t) const {
    return Vector2::lerp(*this, o, t);
  }
  Vector2 normalize() const { return Vector2::normalize(*this); }
  Vector2 perp() const { return Vector2::perp(*this); }
  Vector2 rotate(double radians) const {
    return Vector2::rotate(*this, radians);
  }
  Vector2 rotateAround(const Vector2 &center, double radians) const {
    return Vector2::rotateAround(*this, center, radians);
  }
  Vector2 reflect(const Vector2 &normal) const {
    return Vector2::reflect(*this, normal);
  }

  double dot(const Vector2 &o) const { return Vector2::dot(*this, o); }
  double cross(const Vector2 &o) const { return Vector2::cross(*this, o); }
  double lengthSquared() const { return Vector2::lengthSquared(*this); }
  double length() const { return Vector2::length(*this); }
  double distance(const Vector2 &o) const {
    return Vector2::distance(*this, o);
  }
  double distanceSquared(const Vector2 &o) const {
    return Vector2::distanceSquared(*this, o);
  }
  double angle() const { return Vector2::angle(*this); }
  double angleTo(const Vector2 &o) const {
    return Vector2::angleBetween(*this, o);
  }

  double *toArray() const { return Vector2::toArray(*this); }

  Vector2 operator+(const Vector2 &o) const;
  Vector2 operator-(const Vector2 &o) const;
  Vector2 operator*(double s) const;
  Vector2 operator/(double s) const;
  Vector2 operator-() const;

  Vector2 &operator+=(const Vector2 &o);
  Vector2 &operator-=(const Vector2 &o);
  Vector2 &operator*=(double s);
  Vector2 &operator/=(double s);

  bool operator==(const Vector2 &o) const;
  bool operator!=(const Vector2 &o) const;
};