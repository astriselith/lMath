#pragma once

#include "macro.h"

#include "Math.hpp"
#include "Matrix3.hpp"
#include "Matrix4.hpp"
#include "Vector3.hpp"

template <typename T> class Quaternion {
  template_require_floating_point(T);

private:
  int _order = Math::Vector::DEFAULT_V4;

public:
  T x = 0.0;
  T y = 0.0;
  T z = 0.0;
  T w = 1.0;

  Quaternion() = default;
  Quaternion(T x_, T y_, T z_, T w_);

  static void __sum(const Quaternion<T> &a, const Quaternion<T> &b,
                   Quaternion<T> &out);
  static void __sub(const Quaternion<T> &a, const Quaternion<T> &b,
                   Quaternion<T> &out);
  static void __mul(const Quaternion<T> &a, const Quaternion<T> &b,
                   Quaternion<T> &out);
  static void __mul(const Quaternion<T> &a, T s, Quaternion<T> &out);
  static void __div(const Quaternion<T> &a, T s, Quaternion<T> &out);
  static void __neg(const Quaternion<T> &a, Quaternion<T> &out);
  static void __conjugate(const Quaternion<T> &q, Quaternion<T> &out);
  static void __inverse(const Quaternion<T> &q, Quaternion<T> &out);
  static void __normalize(const Quaternion<T> &q, Quaternion<T> &out);
  static void __lerp(const Quaternion<T> &a, const Quaternion<T> &b, T t,
                    Quaternion<T> &out);
  static void __slerp(const Quaternion<T> &a, const Quaternion<T> &b, T t,
                     Quaternion<T> &out);
  static void __rotate(const Quaternion<T> &q, const Vector3<T> &v,
                      Vector3<T> &out);
  static void __identity(Quaternion<T> &out);
  static void __fromAxisAngle(const Vector3<T> &axis, T radians,
                             Quaternion<T> &out);
  static void __fromEuler(T pitch, T yaw, T roll, Quaternion<T> &out);
  static void __fromMatrix3(const Matrix3<T> &m, Quaternion<T> &out);
  static void __fromMatrix4(const Matrix4<T> &m, Quaternion<T> &out);
  static void __toMatrix3(const Quaternion<T> &q, Matrix3<T> &out);
  static void __toMatrix4(const Quaternion<T> &q, Matrix4<T> &out);

  static void __dot(const Quaternion<T> &a, const Quaternion<T> &b, T &out);
  static void __lengthSquared(const Quaternion<T> &q, T &out);
  static void __length(const Quaternion<T> &q, T &out);
  static void __angle(const Quaternion<T> &q, T &out);
  static void __angleTo(const Quaternion<T> &a, const Quaternion<T> &b, T &out);

  static void __toArray(const Quaternion<T> &q, T *out);
  static void __equals(const Quaternion<T> &a, const Quaternion<T> &b, bool &out);

  static Quaternion<T> _sum(const Quaternion<T> &a, const Quaternion<T> &b);
  static Quaternion<T> _sub(const Quaternion<T> &a, const Quaternion<T> &b);
  static Quaternion<T> _mul(const Quaternion<T> &a, const Quaternion<T> &b);
  static Quaternion<T> _mul(const Quaternion<T> &a, T s);
  static Quaternion<T> _div(const Quaternion<T> &a, T s);
  static Quaternion<T> _neg(const Quaternion<T> &a);
  static Quaternion<T> _conjugate(const Quaternion<T> &q);
  static Quaternion<T> _inverse(const Quaternion<T> &q);
  static Quaternion<T> _normalize(const Quaternion<T> &q);
  static Quaternion<T> _lerp(const Quaternion<T> &a, const Quaternion<T> &b,
                            T t);
  static Quaternion<T> _slerp(const Quaternion<T> &a, const Quaternion<T> &b,
                             T t);
  static Vector3<T> _rotate(const Quaternion<T> &q, const Vector3<T> &v);
  static Quaternion<T> _identity();
  static Quaternion<T> _fromAxisAngle(const Vector3<T> &axis, T radians);
  static Quaternion<T> _fromEuler(T pitch, T yaw, T roll);
  static Quaternion<T> _fromMatrix3(const Matrix3<T> &m);
  static Quaternion<T> _fromMatrix4(const Matrix4<T> &m);
  static Matrix3<T> _toMatrix3(const Quaternion<T> &q);
  static Matrix4<T> _toMatrix4(const Quaternion<T> &q);

  static T _dot(const Quaternion<T> &a, const Quaternion<T> &b);
  static T _lengthSquared(const Quaternion<T> &q);
  static T _length(const Quaternion<T> &q);
  static T _angle(const Quaternion<T> &q);
  static T _angleTo(const Quaternion<T> &a, const Quaternion<T> &b);

  static T *_toArray(const Quaternion<T> &q);
  static bool _equals(const Quaternion<T> &a, const Quaternion<T> &b);

  Quaternion<T> sum(const Quaternion<T> &o) const {
    return Quaternion<T>::_sum(*this, o);
  }
  Quaternion<T> sub(const Quaternion<T> &o) const {
    return Quaternion<T>::_sub(*this, o);
  }
  Quaternion<T> mul(const Quaternion<T> &o) const {
    return Quaternion<T>::_mul(*this, o);
  }
  Quaternion<T> mul(T s) const { inlining return Quaternion<T>::_mul(*this, s); }
  Quaternion<T> div(T s) const { inlining return Quaternion<T>::_div(*this, s); }
  Quaternion<T> neg() const { inlining return Quaternion<T>::_neg(*this); }
  Quaternion<T> conjugate() const { inlining return Quaternion<T>::_conjugate(*this); }
  Quaternion<T> inverse() const { inlining return Quaternion<T>::_inverse(*this); }
  Quaternion<T> normalize() const { inlining return Quaternion<T>::_normalize(*this); }
  Quaternion<T> lerp(const Quaternion<T> &o, T t) const {
    return Quaternion<T>::_lerp(*this, o, t);
  }
  Quaternion<T> slerp(const Quaternion<T> &o, T t) const {
    return Quaternion<T>::_slerp(*this, o, t);
  }
  Vector3<T> rotate(const Vector3<T> &v) const {
    return Quaternion<T>::_rotate(*this, v);
  }
  Matrix3<T> toMatrix3() const { inlining return Quaternion<T>::_toMatrix3(*this); }
  Matrix4<T> toMatrix4() const { inlining return Quaternion<T>::_toMatrix4(*this); }

  T dot(const Quaternion<T> &o) const { inlining return Quaternion<T>::_dot(*this, o); }
  T lengthSquared() const { inlining return Quaternion<T>::_lengthSquared(*this); }
  T length() const { inlining return Quaternion<T>::_length(*this); }
  T angle() const { inlining return Quaternion<T>::_angle(*this); }
  T angleTo(const Quaternion<T> &o) const {
    return Quaternion<T>::_angleTo(*this, o);
  }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Quaternion<T> &o) const { return Quaternion<T>::_equals(*this, o); }
  T *toArray() const { inlining return Quaternion<T>::_toArray(*this); }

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
