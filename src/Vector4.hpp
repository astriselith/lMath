#pragma once

#include "macro.h"
#include <type_traits>

#include "Math.hpp"

template <typename T>
class Vector4 {
private:
  static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type");
  int _order = Math::Vector::DEFAULT_V4;

public:
  T x = 0.0;
  T y = 0.0;
  T z = 0.0;
  T w = 0.0;

  Vector4() = default;
  Vector4(T x_, T y_, T z_, T w_);

  static void _sum(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void _sub(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void _mul(const Vector4<T> &a, T s, Vector4<T> &out);
  static void _div(const Vector4<T> &a, T s, Vector4<T> &out);
  static void _neg(const Vector4<T> &a, Vector4<T> &out);
  static void _min(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void _max(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out);
  static void _clamp(const Vector4<T> &v, const Vector4<T> &lo, const Vector4<T> &hi,
                     Vector4<T> &out);
  static void _lerp(const Vector4<T> &a, const Vector4<T> &b, T t, Vector4<T> &out);
  static void _normalize(const Vector4<T> &v, Vector4<T> &out);

  static void _dot(const Vector4<T> &a, const Vector4<T> &b, T &out);
  static void _lengthSquared(const Vector4<T> &v, T &out);
  static void _length(const Vector4<T> &v, T &out);
  static void _distance(const Vector4<T> &a, const Vector4<T> &b, T &out);
  static void _distanceSquared(const Vector4<T> &a, const Vector4<T> &b, T &out);

  static void _toArray(const Vector4<T> &v, T *out);
  static void _equals(const Vector4<T> &a, const Vector4<T> &b, bool &out);

  static Vector4<T> sum(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> sub(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> mul(const Vector4<T> &a, T s);
  static Vector4<T> div(const Vector4<T> &a, T s);
  static Vector4<T> neg(const Vector4<T> &a);
  static Vector4<T> min(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> max(const Vector4<T> &a, const Vector4<T> &b);
  static Vector4<T> clamp(const Vector4<T> &v, const Vector4<T> &lo, const Vector4<T> &hi);
  static Vector4<T> lerp(const Vector4<T> &a, const Vector4<T> &b, T t);
  static Vector4<T> normalize(const Vector4<T> &v);

  static T dot(const Vector4<T> &a, const Vector4<T> &b);
  static T lengthSquared(const Vector4<T> &v);
  static T length(const Vector4<T> &v);
  static T distance(const Vector4<T> &a, const Vector4<T> &b);
  static T distanceSquared(const Vector4<T> &a, const Vector4<T> &b);

  static T *toArray(const Vector4<T> &v);
  static bool equals(const Vector4<T> &a, const Vector4<T> &b);

  static Vector4<T> zero();
  static Vector4<T> one();
  static Vector4<T> unitX();
  static Vector4<T> unitY();
  static Vector4<T> unitZ();
  static Vector4<T> unitW();

  Vector4<T> sum(const Vector4<T> &o) const { inlining return Vector4<T>::sum(*this, o); }
  Vector4<T> sub(const Vector4<T> &o) const { inlining return Vector4<T>::sub(*this, o); }
  Vector4<T> mul(T s) const { inlining return Vector4<T>::mul(*this, s); }
  Vector4<T> div(T s) const { inlining return Vector4<T>::div(*this, s); }
  Vector4<T> neg() const { inlining return Vector4<T>::neg(*this); }
  Vector4<T> min(const Vector4<T> &o) const { inlining return Vector4<T>::min(*this, o); }
  Vector4<T> max(const Vector4<T> &o) const { inlining return Vector4<T>::max(*this, o); }
  Vector4<T> clamp(const Vector4<T> &lo, const Vector4<T> &hi) const {
    return Vector4<T>::clamp(*this, lo, hi);
  }
  Vector4<T> lerp(const Vector4<T> &o, T t) const {
    return Vector4<T>::lerp(*this, o, t);
  }
  Vector4<T> normalize() const { inlining return Vector4<T>::normalize(*this); }

  T dot(const Vector4<T> &o) const { inlining return Vector4<T>::dot(*this, o); }
  T lengthSquared() const { inlining return Vector4<T>::lengthSquared(*this); }
  T length() const { inlining return Vector4<T>::length(*this); }
  T distance(const Vector4<T> &o) const {
    return Vector4<T>::distance(*this, o);
  }
  T distanceSquared(const Vector4<T> &o) const {
    return Vector4<T>::distanceSquared(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Vector4<T> &o) const { return Vector4<T>::equals(*this, o); }
  T *toArray() const { inlining return Vector4<T>::toArray(*this); }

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
