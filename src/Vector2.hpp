#pragma once

#include "macro.h"
#include <type_traits>

#include "Math.hpp"

template <typename T>
class Vector2 final {

private:
  static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type");
  int _order = Math::Vector::DEFAULT_V2;

public:
  T x = 0.0;
  T y = 0.0;

  Vector2() = default;
  Vector2(T x_, T y_);

  static void _sum(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void _sub(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void _mul(const Vector2<T> &a, T s, Vector2<T> &out);
  static void _div(const Vector2<T> &a, T s, Vector2<T> &out);
  static void _neg(const Vector2<T> &a, Vector2<T> &out);
  static void _min(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void _max(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out);
  static void _clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi,
                     Vector2<T> &out);
  static void _lerp(const Vector2<T> &a, const Vector2<T> &b, T t, Vector2<T> &out);
  static void _normalize(const Vector2<T> &v, Vector2<T> &out);
  static void _perp(const Vector2<T> &v, Vector2<T> &out);
  static void _rotate(const Vector2<T> &v, T radians, Vector2<T> &out);
  static void _rotateAround(const Vector2<T> &v, const Vector2<T> &center,
                            T radians, Vector2<T> &out);
  static void _reflect(const Vector2<T> &v, const Vector2<T> &normal, Vector2<T> &out);

  static void _dot(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void _cross(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void _lengthSquared(const Vector2<T> &v, T &out);
  static void _length(const Vector2<T> &v, T &out);
  static void _distance(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void _distanceSquared(const Vector2<T> &a, const Vector2<T> &b, T &out);
  static void _angle(const Vector2<T> &v, T &out);
  static void _angleBetween(const Vector2<T> &a, const Vector2<T> &b, T &out);

  static void _toArray(const Vector2<T> &v, T *arr);
  static void _equals(const Vector2<T> &a, const Vector2<T> &b, bool &out);

  static Vector2<T> sum(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> sub(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> mul(const Vector2<T> &a, T s);
  static Vector2<T> div(const Vector2<T> &a, T s);
  static Vector2<T> neg(const Vector2<T> &a);
  static Vector2<T> min(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> max(const Vector2<T> &a, const Vector2<T> &b);
  static Vector2<T> clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi);
  static Vector2<T> lerp(const Vector2<T> &a, const Vector2<T> &b, T t);
  static Vector2<T> normalize(const Vector2<T> &v);
  static Vector2<T> perp(const Vector2<T> &v);
  static Vector2<T> rotate(const Vector2<T> &v, T radians);
  static Vector2<T> rotateAround(const Vector2<T> &v, const Vector2<T> &center,
                              T radians);
  static Vector2<T> reflect(const Vector2<T> &v, const Vector2<T> &normal);

  static T dot(const Vector2<T> &a, const Vector2<T> &b);
  static T cross(const Vector2<T> &a, const Vector2<T> &b);
  static T lengthSquared(const Vector2<T> &v);
  static T length(const Vector2<T> &v);
  static T distance(const Vector2<T> &a, const Vector2<T> &b);
  static T distanceSquared(const Vector2<T> &a, const Vector2<T> &b);
  static T angle(const Vector2<T> &v);
  static T angleBetween(const Vector2<T> &a, const Vector2<T> &b);

  static T *toArray(const Vector2<T> &v);
  static bool equals(const Vector2<T> &a, const Vector2<T> &b);

  static Vector2<T> zero();
  static Vector2<T> one();
  static Vector2<T> unitX();
  static Vector2<T> unitY();

  Vector2<T> sum(const Vector2<T> &o) const { inlining return Vector2<T>::sum(*this, o); }
  Vector2<T> sub(const Vector2<T> &o) const { inlining return Vector2<T>::sub(*this, o); }
  Vector2<T> mul(T s) const { inlining return Vector2<T>::mul(*this, s); }
  Vector2<T> div(T s) const { inlining return Vector2<T>::div(*this, s); }
  Vector2<T> neg() const { inlining return Vector2<T>::neg(*this); }
  Vector2<T> min(const Vector2<T> &o) const { inlining return Vector2<T>::min(*this, o); }
  Vector2<T> max(const Vector2<T> &o) const { inlining return Vector2<T>::max(*this, o); }
  Vector2<T> clamp(const Vector2<T> &lo, const Vector2<T> &hi) const {
    return Vector2<T>::clamp(*this, lo, hi);
  }
  Vector2<T> lerp(const Vector2<T> &o, T t) const {
    return Vector2<T>::lerp(*this, o, t);
  }
  Vector2<T> normalize() const { inlining return Vector2<T>::normalize(*this); }
  Vector2<T> perp() const { inlining return Vector2<T>::perp(*this); }
  Vector2<T> rotate(T radians) const {
    return Vector2<T>::rotate(*this, radians);
  }
  Vector2<T> rotateAround(const Vector2<T> &center, T radians) const {
    return Vector2<T>::rotateAround(*this, center, radians);
  }
  Vector2<T> reflect(const Vector2<T> &normal) const {
    return Vector2<T>::reflect(*this, normal);
  }

  T dot(const Vector2<T> &o) const { inlining return Vector2<T>::dot(*this, o); }
  T cross(const Vector2<T> &o) const { inlining return Vector2<T>::cross(*this, o); }
  T lengthSquared() const { inlining return Vector2<T>::lengthSquared(*this); }
  T length() const { inlining return Vector2<T>::length(*this); }
  T distance(const Vector2<T> &o) const {
    return Vector2<T>::distance(*this, o);
  }
  T distanceSquared(const Vector2<T> &o) const {
    return Vector2<T>::distanceSquared(*this, o);
  }
  T angle() const { inlining return Vector2<T>::angle(*this); }
  T angleTo(const Vector2<T> &o) const {
    return Vector2<T>::angleBetween(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Vector2<T> &o) const { return Vector2<T>::equals(*this, o); }
  T *toArray() const { inlining return Vector2<T>::toArray(*this); }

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
