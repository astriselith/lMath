#pragma once

#include "macro.h"

#include "Math.hpp"

template <typename T>
class Vector3 {
private:
  template_require_floating_point(T);
  int _order = Math::Vector::DEFAULT_V3;

public:
  T x = 0.0;
  T y = 0.0;
  T z = 0.0;

  Vector3() = default;
  Vector3(T x_, T y_, T z_);

  static void __sum(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void __sub(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void __mul(const Vector3<T> &a, T s, Vector3<T> &out);
  static void __div(const Vector3<T> &a, T s, Vector3<T> &out);
  static void __neg(const Vector3<T> &a, Vector3<T> &out);
  static void __min(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void __max(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void __clamp(const Vector3<T> &v, const Vector3<T> &lo, const Vector3<T> &hi,
                     Vector3<T> &out);
  static void __lerp(const Vector3<T> &a, const Vector3<T> &b, T t, Vector3<T> &out);
  static void __normalize(const Vector3<T> &v, Vector3<T> &out);
  static void __cross(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void __reflect(const Vector3<T> &v, const Vector3<T> &normal, Vector3<T> &out);
  static void __refract(const Vector3<T> &v, const Vector3<T> &normal, T eta,
                       Vector3<T> &out);

  static void __dot(const Vector3<T> &a, const Vector3<T> &b, T &out);
  static void __lengthSquared(const Vector3<T> &v, T &out);
  static void __length(const Vector3<T> &v, T &out);
  static void __distance(const Vector3<T> &a, const Vector3<T> &b, T &out);
  static void __distanceSquared(const Vector3<T> &a, const Vector3<T> &b, T &out);

  static void __toArray(const Vector3<T> &v, T *out);
  static void __equals(const Vector3<T> &a, const Vector3<T> &b, bool &out);

  static Vector3<T> _sum(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> _sub(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> _mul(const Vector3<T> &a, T s);
  static Vector3<T> _div(const Vector3<T> &a, T s);
  static Vector3<T> _neg(const Vector3<T> &a);
  static Vector3<T> _min(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> _max(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> _clamp(const Vector3<T> &v, const Vector3<T> &lo, const Vector3<T> &hi);
  static Vector3<T> _lerp(const Vector3<T> &a, const Vector3<T> &b, T t);
  static Vector3<T> _normalize(const Vector3<T> &v);
  static Vector3<T> _cross(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> _reflect(const Vector3<T> &v, const Vector3<T> &normal);
  static Vector3<T> _refract(const Vector3<T> &v, const Vector3<T> &normal, T eta);

  static T _dot(const Vector3<T> &a, const Vector3<T> &b);
  static T _lengthSquared(const Vector3<T> &v);
  static T _length(const Vector3<T> &v);
  static T _distance(const Vector3<T> &a, const Vector3<T> &b);
  static T _distanceSquared(const Vector3<T> &a, const Vector3<T> &b);

  static T *_toArray(const Vector3<T> &v);
  static bool _equals(const Vector3<T> &a, const Vector3<T> &b);

  static Vector3<T> _zero();
  static Vector3<T> _one();
  static Vector3<T> _unitX();
  static Vector3<T> _unitY();
  static Vector3<T> _unitZ();

  Vector3<T> sum(const Vector3<T> &o) const { inlining return Vector3<T>::_sum(*this, o); }
  Vector3<T> sub(const Vector3<T> &o) const { inlining return Vector3<T>::_sub(*this, o); }
  Vector3<T> mul(T s) const { inlining return Vector3<T>::_mul(*this, s); }
  Vector3<T> div(T s) const { inlining return Vector3<T>::_div(*this, s); }
  Vector3<T> neg() const { inlining return Vector3<T>::_neg(*this); }
  Vector3<T> min(const Vector3<T> &o) const { inlining return Vector3<T>::_min(*this, o); }
  Vector3<T> max(const Vector3<T> &o) const { inlining return Vector3<T>::_max(*this, o); }
  Vector3<T> clamp(const Vector3<T> &lo, const Vector3<T> &hi) const {
    return Vector3<T>::_clamp(*this, lo, hi);
  }
  Vector3<T> lerp(const Vector3<T> &o, T t) const {
    return Vector3<T>::_lerp(*this, o, t);
  }
  Vector3<T> normalize() const { inlining return Vector3<T>::_normalize(*this); }
  Vector3<T> cross(const Vector3<T> &o) const { inlining return Vector3<T>::_cross(*this, o); }
  Vector3<T> reflect(const Vector3<T> &normal) const {
    return Vector3<T>::_reflect(*this, normal);
  }
  Vector3<T> refract(const Vector3<T> &normal, T eta) const {
    return Vector3<T>::_refract(*this, normal, eta);
  }

  T dot(const Vector3<T> &o) const { inlining return Vector3<T>::_dot(*this, o); }
  T lengthSquared() const { inlining return Vector3<T>::_lengthSquared(*this); }
  T length() const { inlining return Vector3<T>::_length(*this); }
  T distance(const Vector3<T> &o) const {
    return Vector3<T>::_distance(*this, o);
  }
  T distanceSquared(const Vector3<T> &o) const {
    return Vector3<T>::_distanceSquared(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Vector3<T> &o) const { return Vector3<T>::_equals(*this, o); }
  T *toArray() const { inlining return Vector3<T>::_toArray(*this); }
  Vector3<T> operator+(const Vector3<T> &o) const;
  Vector3<T> operator-(const Vector3<T> &o) const;
  Vector3<T> operator*(const Vector3<T> &o) const;
  Vector3<T> operator/(const Vector3<T> &o) const;
  Vector3<T> operator*(T s) const;
  Vector3<T> operator/(T s) const;
  Vector3<T> operator-() const;

  Vector3<T> &operator+=(const Vector3<T> &o);
  Vector3<T> &operator-=(const Vector3<T> &o);
  Vector3<T> &operator*=(const Vector3<T> &o);
  Vector3<T> &operator/=(const Vector3<T> &o);
  Vector3<T> &operator*=(T s);
  Vector3<T> &operator/=(T s);

  bool operator==(const Vector3<T> &o) const;
  bool operator!=(const Vector3<T> &o) const;
};

template <typename T>
Vector3<T> operator*(T s, const Vector3<T> &v) { return v * s; }


using Vector3F = Vector3<float>;
using Vector3D = Vector3<double>;

#include "Vector3.tpp"
