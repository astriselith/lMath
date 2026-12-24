#pragma once

#include "macro.h"

#include "Math.hpp"

template <typename T>
class Vector2 final {

private:
  template_require_floating_point(T);
  int _order = Math::Vector::DEFAULT_V2;

public:
  T x = 0.0;
  T y = 0.0;

  Vector2() = default;
  Vector2(T x_, T y_);

  static void __sum(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void __sub(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void __mul(const Vector2<T> &a, T s, Vector2<T> &out);
  static void __div(const Vector2<T> &a, T s, Vector2<T> &out);
  static void __neg(const Vector2<T> &a, Vector2<T> &out);
  static void __min(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void __max(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void __clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi,
                     Vector2<T> &out);
  static void __lerp(const Vector2<T> &a, const Vector2<T> &b, T t, Vector2<T> &out);
  static void __normalize(const Vector2<T> &v, Vector2<T> &out);
  static void __perp(const Vector2<T> &v, Vector2<T> &out);
  static void __rotate(const Vector2<T> &v, T radians, Vector2<T> &out);
  static void __rotateAround(const Vector2<T> &v, const Vector2<T> &center,
                            T radians, Vector2<T> &out);
  static void __reflect(const Vector2<T> &v, const Vector2<T> &normal, Vector2<T> &out);

  static void __dot(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void __cross(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void __lengthSquared(const Vector2<T> &v, T &out);
  static void __length(const Vector2<T> &v, T &out);
  static void __distance(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void __distanceSquared(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void __angle(const Vector2<T> &v, T &out);
  static void __angleBetween(const Vector2<T> &a, const Vector2<T> &b, T &out);

  static void __toArray(const Vector2<T> &v, T *arr);
  static void __equals(const Vector2<T> &a, const Vector2<T> &b, bool &out);

  static Vector2<T> _sum(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> _sub(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> _mul(const Vector2<T> &a, T s);
  static Vector2<T> _div(const Vector2<T> &a, T s);
  static Vector2<T> _neg(const Vector2<T> &a);
  static Vector2<T> _min(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> _max(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> _clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi);
  static Vector2<T> _lerp(const Vector2<T> &a, const Vector2<T> &b, T t);
  static Vector2<T> _normalize(const Vector2<T> &v);
  static Vector2<T> _perp(const Vector2<T> &v);
  static Vector2<T> _rotate(const Vector2<T> &v, T radians);
  static Vector2<T> _rotateAround(const Vector2<T> &v, const Vector2<T> &center,
                              T radians);
  static Vector2<T> _reflect(const Vector2<T> &v, const Vector2<T> &normal);

  static T _dot(const Vector2<T> &a, const Vector2<T> &b);
  static T _cross(const Vector2<T> &a, const Vector2<T> &b);
  static T _lengthSquared(const Vector2<T> &v);
  static T _length(const Vector2<T> &v);
  static T _distance(const Vector2<T> &a, const Vector2<T> &b);
  static T _distanceSquared(const Vector2<T> &a, const Vector2<T> &b);
  static T _angle(const Vector2<T> &v);
  static T _angleBetween(const Vector2<T> &a, const Vector2<T> &b);

  static T *_toArray(const Vector2<T> &v);
  static bool _equals(const Vector2<T> &a, const Vector2<T> &b);

  static Vector2<T> _zero();
  static Vector2<T> _one();
  static Vector2<T> _unitX();
  static Vector2<T> _unitY();

  Vector2<T> sum(const Vector2<T> &o) const { inlining return Vector2<T>::_sum(*this, o); }
  Vector2<T> sub(const Vector2<T> &o) const { inlining return Vector2<T>::_sub(*this, o); }
  Vector2<T> mul(T s) const { inlining return Vector2<T>::_mul(*this, s); }
  Vector2<T> div(T s) const { inlining return Vector2<T>::_div(*this, s); }
  Vector2<T> neg() const { inlining return Vector2<T>::_neg(*this); }
  Vector2<T> min(const Vector2<T> &o) const { inlining return Vector2<T>::_min(*this, o); }
  Vector2<T> max(const Vector2<T> &o) const { inlining return Vector2<T>::_max(*this, o); }
  Vector2<T> clamp(const Vector2<T> &lo, const Vector2<T> &hi) const {
    return Vector2<T>::_clamp(*this, lo, hi);
  }
  Vector2<T> lerp(const Vector2<T> &o, T t) const {
    return Vector2<T>::_lerp(*this, o, t);
  }
  Vector2<T> normalize() const { inlining return Vector2<T>::_normalize(*this); }
  Vector2<T> perp() const { inlining return Vector2<T>::_perp(*this); }
  Vector2<T> rotate(T radians) const {
    return Vector2<T>::_rotate(*this, radians);
  }
  Vector2<T> rotateAround(const Vector2<T> &center, T radians) const {
    return Vector2<T>::_rotateAround(*this, center, radians);
  }
  Vector2<T> reflect(const Vector2<T> &normal) const {
    return Vector2<T>::_reflect(*this, normal);
  }

  T dot(const Vector2<T> &o) const { inlining return Vector2<T>::_dot(*this, o); }
  T cross(const Vector2<T> &o) const { inlining return Vector2<T>::_cross(*this, o); }
  T lengthSquared() const { inlining return Vector2<T>::_lengthSquared(*this); }
  T length() const { inlining return Vector2<T>::_length(*this); }
  T distance(const Vector2<T> &o) const {
    return Vector2<T>::_distance(*this, o);
  }
  T distanceSquared(const Vector2<T> &o) const {
    return Vector2<T>::_distanceSquared(*this, o);
  }
  T angle() const { inlining return Vector2<T>::_angle(*this); }
  T angleTo(const Vector2<T> &o) const {
    return Vector2<T>::_angleBetween(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Vector2<T> &o) const { return Vector2<T>::_equals(*this, o); }
  T *toArray() const { inlining return Vector2<T>::_toArray(*this); }

  Vector2<T> operator+(const Vector2<T> &o) const;
  Vector2<T> operator-(const Vector2<T> &o) const;
  Vector2<T> operator*(const Vector2<T> &o) const;
  Vector2<T> operator/(const Vector2<T> &o) const;
  Vector2<T> operator*(T s) const;
  Vector2<T> operator/(T s) const;
  Vector2<T> operator-() const;

  Vector2<T> &operator+=(const Vector2<T> &o);
  Vector2<T> &operator-=(const Vector2<T> &o);
  Vector2<T> &operator*=(const Vector2<T> &o);
  Vector2<T> &operator/=(const Vector2<T> &o);
  Vector2<T> &operator*=(T s);
  Vector2<T> &operator/=(T s);

  bool operator==(const Vector2<T> &o) const;
  bool operator!=(const Vector2<T> &o) const;
};

template <typename T>
Vector2<T> operator*(T s, const Vector2<T> &v) { return v * s; }


using Vector2F = Vector2<float>;
using Vector2D = Vector2<double>;

#include "Vector2.tpp"
