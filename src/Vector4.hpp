#pragma once

#include "macro.h"

#include "Math.hpp"

template <typename T>
class Vector4 {
private:
  template_require_floating_point(T);
  int _order = Math::Vector::DEFAULT_V4;

public:
  T x = 0.0;
  T y = 0.0;
  T z = 0.0;
  T w = 0.0;

  Vector4() = default;
  Vector4(T x_, T y_, T z_, T w_);

  static void __sum(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void __sub(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void __mul(const Vector4<T> &a, T s, Vector4<T> &out);
  static void __div(const Vector4<T> &a, T s, Vector4<T> &out);
  static void __neg(const Vector4<T> &a, Vector4<T> &out);
  static void __min(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void __max(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void __clamp(const Vector4<T> &v, const Vector4<T> &lo, const Vector4<T> &hi,
                     Vector4<T> &out);
  static void __lerp(const Vector4<T> &a, const Vector4<T> &b, T t, Vector4<T> &out);
  static void __normalize(const Vector4<T> &v, Vector4<T> &out);

  static void __dot(const Vector4<T> &a, const Vector4<T> &b, T &out);
  static void __lengthSquared(const Vector4<T> &v, T &out);
  static void __length(const Vector4<T> &v, T &out);
  static void __distance(const Vector4<T> &a, const Vector4<T> &b, T &out);
  static void __distanceSquared(const Vector4<T> &a, const Vector4<T> &b, T &out);

  static void __toArray(const Vector4<T> &v, T *out);
  static void __equals(const Vector4<T> &a, const Vector4<T> &b, bool &out);

  static Vector4<T> _sum(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> _sub(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> _mul(const Vector4<T> &a, T s);
  static Vector4<T> _div(const Vector4<T> &a, T s);
  static Vector4<T> _neg(const Vector4<T> &a);
  static Vector4<T> _min(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> _max(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> _clamp(const Vector4<T> &v, const Vector4<T> &lo, const Vector4<T> &hi);
  static Vector4<T> _lerp(const Vector4<T> &a, const Vector4<T> &b, T t);
  static Vector4<T> _normalize(const Vector4<T> &v);

  static T _dot(const Vector4<T> &a, const Vector4<T> &b);
  static T _lengthSquared(const Vector4<T> &v);
  static T _length(const Vector4<T> &v);
  static T _distance(const Vector4<T> &a, const Vector4<T> &b);
  static T _distanceSquared(const Vector4<T> &a, const Vector4<T> &b);

  static T *_toArray(const Vector4<T> &v);
  static bool _equals(const Vector4<T> &a, const Vector4<T> &b);

  static Vector4<T> _zero();
  static Vector4<T> _one();
  static Vector4<T> _unitX();
  static Vector4<T> _unitY();
  static Vector4<T> _unitZ();
  static Vector4<T> _unitW();

  Vector4<T> sum(const Vector4<T> &o) const { inlining return Vector4<T>::_sum(*this, o); }
  Vector4<T> sub(const Vector4<T> &o) const { inlining return Vector4<T>::_sub(*this, o); }
  Vector4<T> mul(T s) const { inlining return Vector4<T>::_mul(*this, s); }
  Vector4<T> div(T s) const { inlining return Vector4<T>::_div(*this, s); }
  Vector4<T> neg() const { inlining return Vector4<T>::_neg(*this); }
  Vector4<T> min(const Vector4<T> &o) const { inlining return Vector4<T>::_min(*this, o); }
  Vector4<T> max(const Vector4<T> &o) const { inlining return Vector4<T>::_max(*this, o); }
  Vector4<T> clamp(const Vector4<T> &lo, const Vector4<T> &hi) const {
    return Vector4<T>::_clamp(*this, lo, hi);
  }
  Vector4<T> lerp(const Vector4<T> &o, T t) const {
    return Vector4<T>::_lerp(*this, o, t);
  }
  Vector4<T> normalize() const { inlining return Vector4<T>::_normalize(*this); }

  T dot(const Vector4<T> &o) const { inlining return Vector4<T>::_dot(*this, o); }
  T lengthSquared() const { inlining return Vector4<T>::_lengthSquared(*this); }
  T length() const { inlining return Vector4<T>::_length(*this); }
  T distance(const Vector4<T> &o) const {
    return Vector4<T>::_distance(*this, o);
  }
  T distanceSquared(const Vector4<T> &o) const {
    return Vector4<T>::_distanceSquared(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Vector4<T> &o) const { return Vector4<T>::_equals(*this, o); }
  T *toArray() const { inlining return Vector4<T>::_toArray(*this); }

  Vector4<T> operator+(const Vector4<T> &o) const;
  Vector4<T> operator-(const Vector4<T> &o) const;
  Vector4<T> operator*(const Vector4<T> &o) const;
  Vector4<T> operator/(const Vector4<T> &o) const;
  Vector4<T> operator*(T s) const;
  Vector4<T> operator/(T s) const;
  Vector4<T> operator-() const;

  Vector4<T> &operator+=(const Vector4<T> &o);
  Vector4<T> &operator-=(const Vector4<T> &o);
  Vector4<T> &operator*=(const Vector4<T> &o);
  Vector4<T> &operator/=(const Vector4<T> &o);
  Vector4<T> &operator*=(T s);
  Vector4<T> &operator/=(T s);

  bool operator==(const Vector4<T> &o) const;
  bool operator!=(const Vector4<T> &o) const;
};

template <typename T>
Vector4<T> operator*(T s, const Vector4<T> &v) { return v * s; }


using Vector4F = Vector4<float>;
using Vector4D = Vector4<double>;

#include "Vector4.tpp"
