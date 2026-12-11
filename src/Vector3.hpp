#pragma once

#include "macro.h"
#include <type_traits>

#include "Math.hpp"

template <typename T>
class Vector3 {
private:
  static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type");
  int _order = Math::Vector::DEFAULT_V3;

public:
  T x = 0.0;
  T y = 0.0;
  T z = 0.0;

  Vector3() = default;
  Vector3(T x_, T y_, T z_);

  static void _sum(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void _sub(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void _mul(const Vector3<T> &a, T s, Vector3<T> &out);
  static void _div(const Vector3<T> &a, T s, Vector3<T> &out);
  static void _neg(const Vector3<T> &a, Vector3<T> &out);
  static void _min(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void _max(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void _clamp(const Vector3<T> &v, const Vector3<T> &lo, const Vector3<T> &hi,
                     Vector3<T> &out);
  static void _lerp(const Vector3<T> &a, const Vector3<T> &b, T t, Vector3<T> &out);
  static void _normalize(const Vector3<T> &v, Vector3<T> &out);
  static void _cross(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out);
  static void _reflect(const Vector3<T> &v, const Vector3<T> &normal, Vector3<T> &out);
  static void _refract(const Vector3<T> &v, const Vector3<T> &normal, T eta,
                       Vector3<T> &out);

  static void _dot(const Vector3<T> &a, const Vector3<T> &b, T &out);
  static void _lengthSquared(const Vector3<T> &v, T &out);
  static void _length(const Vector3<T> &v, T &out);
  static void _distance(const Vector3<T> &a, const Vector3<T> &b, T &out);
  static void _distanceSquared(const Vector3<T> &a, const Vector3<T> &b, T &out);

  static void _toArray(const Vector3<T> &v, T *out);
  static void _equals(const Vector3<T> &a, const Vector3<T> &b, bool &out);

  static Vector3<T> sum(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> sub(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> mul(const Vector3<T> &a, T s);
  static Vector3<T> div(const Vector3<T> &a, T s);
  static Vector3<T> neg(const Vector3<T> &a);
  static Vector3<T> min(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> max(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> clamp(const Vector3<T> &v, const Vector3<T> &lo, const Vector3<T> &hi);
  static Vector3<T> lerp(const Vector3<T> &a, const Vector3<T> &b, T t);
  static Vector3<T> normalize(const Vector3<T> &v);
  static Vector3<T> cross(const Vector3<T> &a, const Vector3<T> &b);
  static Vector3<T> reflect(const Vector3<T> &v, const Vector3<T> &normal);
  static Vector3<T> refract(const Vector3<T> &v, const Vector3<T> &normal, T eta);

  static T dot(const Vector3<T> &a, const Vector3<T> &b);
  static T lengthSquared(const Vector3<T> &v);
  static T length(const Vector3<T> &v);
  static T distance(const Vector3<T> &a, const Vector3<T> &b);
  static T distanceSquared(const Vector3<T> &a, const Vector3<T> &b);

  static T *toArray(const Vector3<T> &v);
  static bool equals(const Vector3<T> &a, const Vector3<T> &b);

  static Vector3<T> zero();
  static Vector3<T> one();
  static Vector3<T> unitX();
  static Vector3<T> unitY();
  static Vector3<T> unitZ();

  Vector3<T> sum(const Vector3<T> &o) const { inlining return Vector3<T>::sum(*this, o); }
  Vector3<T> sub(const Vector3<T> &o) const { inlining return Vector3<T>::sub(*this, o); }
  Vector3<T> mul(T s) const { inlining return Vector3<T>::mul(*this, s); }
  Vector3<T> div(T s) const { inlining return Vector3<T>::div(*this, s); }
  Vector3<T> neg() const { inlining return Vector3<T>::neg(*this); }
  Vector3<T> min(const Vector3<T> &o) const { inlining return Vector3<T>::min(*this, o); }
  Vector3<T> max(const Vector3<T> &o) const { inlining return Vector3<T>::max(*this, o); }
  Vector3<T> clamp(const Vector3<T> &lo, const Vector3<T> &hi) const {
    return Vector3<T>::clamp(*this, lo, hi);
  }
  Vector3<T> lerp(const Vector3<T> &o, T t) const {
    return Vector3<T>::lerp(*this, o, t);
  }
  Vector3<T> normalize() const { inlining return Vector3<T>::normalize(*this); }
  Vector3<T> cross(const Vector3<T> &o) const { inlining return Vector3<T>::cross(*this, o); }
  Vector3<T> reflect(const Vector3<T> &normal) const {
    return Vector3<T>::reflect(*this, normal);
  }
  Vector3<T> refract(const Vector3<T> &normal, T eta) const {
    return Vector3<T>::refract(*this, normal, eta);
  }

  T dot(const Vector3<T> &o) const { inlining return Vector3<T>::dot(*this, o); }
  T lengthSquared() const { inlining return Vector3<T>::lengthSquared(*this); }
  T length() const { inlining return Vector3<T>::length(*this); }
  T distance(const Vector3<T> &o) const {
    return Vector3<T>::distance(*this, o);
  }
  T distanceSquared(const Vector3<T> &o) const {
    return Vector3<T>::distanceSquared(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Vector3<T> &o) const { return Vector3<T>::equals(*this, o); }
  T *toArray() const { inlining return Vector3<T>::toArray(*this); }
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
