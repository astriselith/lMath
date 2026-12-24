#pragma once

#include "macro.h"

#include "Math.hpp"
#include "Vector3.hpp"
#include "Vector4.hpp"

template <typename T>
class Matrix4 {
private:
  template_require_floating_point(T);
  int _order = Math::Matrix::DEFAULT;

public:
  T m00 = 1.0, m01 = 0.0, m02 = 0.0, m03 = 0.0;
  T m10 = 0.0, m11 = 1.0, m12 = 0.0, m13 = 0.0;
  T m20 = 0.0, m21 = 0.0, m22 = 1.0, m23 = 0.0;
  T m30 = 0.0, m31 = 0.0, m32 = 0.0, m33 = 1.0;

  Matrix4() = default;
  Matrix4(T m00_, T m01_, T m02_, T m03_, T m10_,
          T m11_, T m12_, T m13_, T m20_, T m21_,
          T m22_, T m23_, T m30_, T m31_, T m32_,
          T m33_);

  static void __sum(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out);
  static void __sub(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out);
  static void __mul(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out);
  static void __mul(const Matrix4<T> &a, T s, Matrix4<T> &out);
  static void __mul(const Matrix4<T> &a, const Vector4<T> &v, Vector4<T> &out);
  static void __div(const Matrix4<T> &a, T s, Matrix4<T> &out);
  static void __neg(const Matrix4<T> &a, Matrix4<T> &out);
  static void __transpose(const Matrix4<T> &a, Matrix4<T> &out);
  static void __inverse(const Matrix4<T> &a, Matrix4<T> &out);
  static void __identity(Matrix4<T> &out);
  static void __zero(Matrix4<T> &out);
  static void __translate(T tx, T ty, T tz, Matrix4<T> &out);
  static void __translate(const Vector3<T> &t, Matrix4<T> &out);
  static void __scale(T sx, T sy, T sz, Matrix4<T> &out);
  static void __scale(T s, Matrix4<T> &out);
  static void __scale(const Vector3<T> &s, Matrix4<T> &out);
  static void __rotateX(T radians, Matrix4<T> &out);
  static void __rotateY(T radians, Matrix4<T> &out);
  static void __rotateZ(T radians, Matrix4<T> &out);
  static void __rotate(T radians, const Vector3<T> &axis, Matrix4<T> &out);
  static void __perspective(T fovY, T aspect, T zNear,
                           T zFar, Matrix4<T> &out);
  static void __orthographic(T left, T right, T bottom,
                            T top, T zNear, T zFar,
                            Matrix4<T> &out);
  static void __lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                      const Vector3<T> &up, Matrix4<T> &out);

  static void __transformPoint(const Matrix4<T> &m, const Vector3<T> &v, Vector3<T> &out);

  static void __determinant(const Matrix4<T> &a, T &out);
  static void __trace(const Matrix4<T> &a, T &out);
  static void __equals(const Matrix4<T> &a, const Matrix4<T> &b, bool &out);
  static void __toArray(const Matrix4<T> &a, T *arr);

  static Matrix4<T> _sum(const Matrix4<T> &a, const Matrix4<T> &b);
  static Matrix4<T> _sub(const Matrix4<T> &a, const Matrix4<T> &b);
  static Matrix4<T> _mul(const Matrix4<T> &a, const Matrix4<T> &b);
  static Matrix4<T> _mul(const Matrix4<T> &a, T s);
  static Vector4<T> _mul(const Matrix4<T> &a, const Vector4<T> &v);
  static Matrix4<T> _div(const Matrix4<T> &a, T s);
  static Matrix4<T> _neg(const Matrix4<T> &a);
  static Matrix4<T> _transpose(const Matrix4<T> &a);
  static Matrix4<T> _inverse(const Matrix4<T> &a);
  static Matrix4<T> _identity();
  static Matrix4<T> _zero();
  static Matrix4<T> _translate(T tx, T ty, T tz);
  static Matrix4<T> _translate(const Vector3<T> &t);
  static Matrix4<T> _scale(T sx, T sy, T sz);
  static Matrix4<T> _scale(T s);
  static Matrix4<T> _scale(const Vector3<T> &s);
  static Matrix4<T> _rotateX(T radians);
  static Matrix4<T> _rotateY(T radians);
  static Matrix4<T> _rotateZ(T radians);
  static Matrix4<T> _rotate(T radians, const Vector3<T> &axis);
  static Matrix4<T> _perspective(T fovY, T aspect, T zNear,
                             T zFar);
  static Matrix4<T> _orthographic(T left, T right, T bottom,
                              T top, T zNear, T zFar);
  static Matrix4<T> _lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                        const Vector3<T> &up);

  static Vector3<T> _transformPoint(const Matrix4<T> &m, const Vector3<T> &v);

  static T _determinant(const Matrix4<T> &a);
  static T _trace(const Matrix4<T> &a);
  static bool _equals(const Matrix4<T> &a, const Matrix4<T> &b);
  static T *_toArray(const Matrix4<T> &a);

  Matrix4<T> sum(const Matrix4<T> &o) const { inlining return Matrix4<T>::_sum(*this, o); }
  Matrix4<T> sub(const Matrix4<T> &o) const { inlining return Matrix4<T>::_sub(*this, o); }
  Matrix4<T> mul(const Matrix4<T> &o) const { inlining return Matrix4<T>::_mul(*this, o); }
  Matrix4<T> mul(T s) const { inlining return Matrix4<T>::_mul(*this, s); }
  Vector4<T> mul(const Vector4<T> &v) const { inlining return Matrix4<T>::_mul(*this, v); }
  Matrix4<T> div(T s) const { inlining return Matrix4<T>::_div(*this, s); }
  Matrix4<T> neg() const { inlining return Matrix4<T>::_neg(*this); }
  Matrix4<T> transpose() const { inlining return Matrix4<T>::_transpose(*this); }
  Matrix4<T> inverse() const { inlining return Matrix4<T>::_inverse(*this); }

  Vector3<T> transformPoint(const Vector3<T> &v) const {
    return Matrix4<T>::_transformPoint(*this, v);
  }

  T determinant() const { inlining return Matrix4<T>::_determinant(*this); }
  T trace() const { inlining return Matrix4<T>::_trace(*this); }
  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Matrix4<T> &o) const { return Matrix4<T>::_equals(*this, o); }
  T *toArray() const { inlining return Matrix4<T>::_toArray(*this); }

  Matrix4<T> operator+(const Matrix4<T> &o) const;
  Matrix4<T> operator-(const Matrix4<T> &o) const;
  Matrix4<T> operator*(const Matrix4<T> &o) const;
  Matrix4<T> operator*(T s) const;
  Vector4<T> operator*(const Vector4<T> &v) const;
  Matrix4<T> operator/(T s) const;
  Matrix4<T> operator-() const;

  Matrix4<T> &operator+=(const Matrix4<T> &o);
  Matrix4<T> &operator-=(const Matrix4<T> &o);
  Matrix4<T> &operator*=(const Matrix4<T> &o);
  Matrix4<T> &operator*=(T s);
  Matrix4<T> &operator/=(T s);

  bool operator==(const Matrix4<T> &o) const;
  bool operator!=(const Matrix4<T> &o) const;
};

template <typename T>
Matrix4<T> operator*(T s, const Matrix4<T> &m) { return m * s; }


using Matrix4F = Matrix4<float>;
using Matrix4D = Matrix4<double>;

#include "Matrix4.tpp"
