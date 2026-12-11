#pragma once

#include "macro.h"
#include <type_traits>

#include "Math.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"
#include "Vector3.hpp"

template <typename T> class Quaternion {
  static_assert(std::is_arithmetic_v<T>,
                "Quaternion<T> requires an arithmetic type");

private:
  int _order = Math::Vector::DEFAULT_V4;

public:
  T x = 0.0;
  T y = 0.0;
  T z = 0.0;
  T w = 1.0;

  Quaternion() = default;
  Quaternion(T x_, T y_, T z_, T w_);

  static void _sum(const Quaternion<T> &a, const Quaternion<T> &b,
                   Quaternion<T> &out);
  static void _sub(const Quaternion<T> &a, const Quaternion<T> &b,
                   Quaternion<T> &out);
  static void _mul(const Quaternion<T> &a, const Quaternion<T> &b,
                   Quaternion<T> &out);
  static void _mul(const Quaternion<T> &a, T s, Quaternion<T> &out);
  static void _div(const Quaternion<T> &a, T s, Quaternion<T> &out);
  static void _neg(const Quaternion<T> &a, Quaternion<T> &out);
  static void _conjugate(const Quaternion<T> &q, Quaternion<T> &out);
  static void _inverse(const Quaternion<T> &q, Quaternion<T> &out);
  static void _normalize(const Quaternion<T> &q, Quaternion<T> &out);
  static void _lerp(const Quaternion<T> &a, const Quaternion<T> &b, T t,
                    Quaternion<T> &out);
  static void _slerp(const Quaternion<T> &a, const Quaternion<T> &b, T t,
                     Quaternion<T> &out);
  static void _rotate(const Quaternion<T> &q, const Vector3<T> &v,
                      Vector3<T> &out);
  static void _identity(Quaternion<T> &out);
  static void _fromAxisAngle(const Vector3<T> &axis, T radians,
                             Quaternion<T> &out);
  static void _fromEuler(T pitch, T yaw, T roll, Quaternion<T> &out);
  static void _fromMatrix3(const Matrix3<T> &m, Quaternion<T> &out);
  static void _fromMatrix4(const Matrix4<T> &m, Quaternion<T> &out);
  static void _toMatrix3(const Quaternion<T> &q, Matrix3<T> &out);
  static void _toMatrix4(const Quaternion<T> &q, Matrix4<T> &out);

  static void _dot(const Quaternion<T> &a, const Quaternion<T> &b, T &out);
  static void _lengthSquared(const Quaternion<T> &q, T &out);
  static void _length(const Quaternion<T> &q, T &out);
  static void _angle(const Quaternion<T> &q, T &out);
  static void _angleTo(const Quaternion<T> &a, const Quaternion<T> &b, T &out);

  static void _toArray(const Quaternion<T> &q, T *out);
  static void _equals(const Quaternion<T> &a, const Quaternion<T> &b, bool &out);

  static Quaternion<T> sum(const Quaternion<T> &a, const Quaternion<T> &b);
  static Quaternion<T> sub(const Quaternion<T> &a, const Quaternion<T> &b);
  static Quaternion<T> mul(const Quaternion<T> &a, const Quaternion<T> &b);
  static Quaternion<T> mul(const Quaternion<T> &a, T s);
  static Quaternion<T> div(const Quaternion<T> &a, T s);
  static Quaternion<T> neg(const Quaternion<T> &a);
  static Quaternion<T> conjugate(const Quaternion<T> &q);
  static Quaternion<T> inverse(const Quaternion<T> &q);
  static Quaternion<T> normalize(const Quaternion<T> &q);
  static Quaternion<T> lerp(const Quaternion<T> &a, const Quaternion<T> &b,
                            T t);
  static Quaternion<T> slerp(const Quaternion<T> &a, const Quaternion<T> &b,
                             T t);
  static Vector3<T> rotate(const Quaternion<T> &q, const Vector3<T> &v);
  static Quaternion<T> identity();
  static Quaternion<T> fromAxisAngle(const Vector3<T> &axis, T radians);
  static Quaternion<T> fromEuler(T pitch, T yaw, T roll);
  static Quaternion<T> fromMatrix3(const Matrix3<T> &m);
  static Quaternion<T> fromMatrix4(const Matrix4<T> &m);
  static Matrix3<T> toMatrix3(const Quaternion<T> &q);
  static Matrix4<T> toMatrix4(const Quaternion<T> &q);

  static T dot(const Quaternion<T> &a, const Quaternion<T> &b);
  static T lengthSquared(const Quaternion<T> &q);
  static T length(const Quaternion<T> &q);
  static T angle(const Quaternion<T> &q);
  static T angleTo(const Quaternion<T> &a, const Quaternion<T> &b);

  static T *toArray(const Quaternion<T> &q);
  static bool equals(const Quaternion<T> &a, const Quaternion<T> &b);

  Quaternion<T> sum(const Quaternion<T> &o) const {
    return Quaternion<T>::sum(*this, o);
  }
  Quaternion<T> sub(const Quaternion<T> &o) const {
    return Quaternion<T>::sub(*this, o);
  }
  Quaternion<T> mul(const Quaternion<T> &o) const {
    return Quaternion<T>::mul(*this, o);
  }
  Quaternion<T> mul(T s) const { inlining return Quaternion<T>::mul(*this, s); }
  Quaternion<T> div(T s) const { inlining return Quaternion<T>::div(*this, s); }
  Quaternion<T> neg() const { inlining return Quaternion<T>::neg(*this); }
  Quaternion<T> conjugate() const { inlining return Quaternion<T>::conjugate(*this); }
  Quaternion<T> inverse() const { inlining return Quaternion<T>::inverse(*this); }
  Quaternion<T> normalize() const { inlining return Quaternion<T>::normalize(*this); }
  Quaternion<T> lerp(const Quaternion<T> &o, T t) const {
    return Quaternion<T>::lerp(*this, o, t);
  }
  Quaternion<T> slerp(const Quaternion<T> &o, T t) const {
    return Quaternion<T>::slerp(*this, o, t);
  }
  Vector3<T> rotate(const Vector3<T> &v) const {
    return Quaternion<T>::rotate(*this, v);
  }
  Matrix3<T> toMatrix3() const { inlining return Quaternion<T>::toMatrix3(*this); }
  Matrix4<T> toMatrix4() const { inlining return Quaternion<T>::toMatrix4(*this); }

  T dot(const Quaternion<T> &o) const { inlining return Quaternion<T>::dot(*this, o); }
  T lengthSquared() const { inlining return Quaternion<T>::lengthSquared(*this); }
  T length() const { inlining return Quaternion<T>::length(*this); }
  T angle() const { inlining return Quaternion<T>::angle(*this); }
  T angleTo(const Quaternion<T> &o) const {
    return Quaternion<T>::angleTo(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Quaternion<T> &o) const { return Quaternion<T>::equals(*this, o); }
  T *toArray() const { inlining return Quaternion<T>::toArray(*this); }

  Quaternion<T> operator+(const Quaternion<T> &o) const;
  Quaternion<T> operator-(const Quaternion<T> &o) const;
  Quaternion<T> operator*(const Quaternion<T> &o) const;
  Quaternion<T> operator/(const Quaternion<T> &o) const;
  Quaternion<T> operator*(T s) const;
  Quaternion<T> operator/(T s) const;
  Quaternion<T> operator-() const;

  Quaternion<T> &operator+=(const Quaternion<T> &o);
  Quaternion<T> &operator-=(const Quaternion<T> &o);
  Quaternion<T> &operator*=(const Quaternion<T> &o);
  Quaternion<T> &operator/=(const Quaternion<T> &o);
  Quaternion<T> &operator*=(T s);
  Quaternion<T> &operator/=(T s);

  bool operator==(const Quaternion<T> &o) const;
  bool operator!=(const Quaternion<T> &o) const;
};

template <typename T>
Quaternion<T> operator*(T s, const Quaternion<T> &q) { return q * s; }

using QuaternionF = Quaternion<float>;
using QuaternionD = Quaternion<double>;

#include "Quaternion.tpp"
