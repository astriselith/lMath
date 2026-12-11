#pragma once

#include "macro.h"
#include <type_traits>

#include "Math.hpp"
#include "Vector3.hpp"
#include "Vector4.hpp"

template <typename T>
class Matrix4 {
private:
  static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type");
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

  static void _sum(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out);
  static void _sub(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out);
  static void _mul(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out);
  static void _mul(const Matrix4<T> &a, T s, Matrix4<T> &out);
  static void _mul(const Matrix4<T> &a, const Vector4<T> &v, Vector4<T> &out);
  static void _div(const Matrix4<T> &a, T s, Matrix4<T> &out);
  static void _neg(const Matrix4<T> &a, Matrix4<T> &out);
  static void _transpose(const Matrix4<T> &a, Matrix4<T> &out);
  static void _inverse(const Matrix4<T> &a, Matrix4<T> &out);
  static void _identity(Matrix4<T> &out);
  static void _zero(Matrix4<T> &out);
  static void _translate(T tx, T ty, T tz, Matrix4<T> &out);
  static void _translate(const Vector3<T> &t, Matrix4<T> &out);
  static void _scale(T sx, T sy, T sz, Matrix4<T> &out);
  static void _scale(T s, Matrix4<T> &out);
  static void _scale(const Vector3<T> &s, Matrix4<T> &out);
  static void _rotateX(T radians, Matrix4<T> &out);
  static void _rotateY(T radians, Matrix4<T> &out);
  static void _rotateZ(T radians, Matrix4<T> &out);
  static void _rotate(T radians, const Vector3<T> &axis, Matrix4<T> &out);
  static void _perspective(T fovY, T aspect, T zNear,
                           T zFar, Matrix4<T> &out);
  static void _orthographic(T left, T right, T bottom,
                            T top, T zNear, T zFar,
                            Matrix4<T> &out);
  static void _lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                      const Vector3<T> &up, Matrix4<T> &out);

  static void _transformPoint(const Matrix4<T> &m, const Vector3<T> &v, Vector3<T> &out);

  static void _determinant(const Matrix4<T> &a, T &out);
  static void _trace(const Matrix4<T> &a, T &out);
  static void _equals(const Matrix4<T> &a, const Matrix4<T> &b, bool &out);
  static void _toArray(const Matrix4<T> &a, T *arr);

  static Matrix4<T> sum(const Matrix4<T> &a, const Matrix4<T> &b);
  static Matrix4<T> sub(const Matrix4<T> &a, const Matrix4<T> &b);
  static Matrix4<T> mul(const Matrix4<T> &a, const Matrix4<T> &b);
  static Matrix4<T> mul(const Matrix4<T> &a, T s);
  static Vector4<T> mul(const Matrix4<T> &a, const Vector4<T> &v);
  static Matrix4<T> div(const Matrix4<T> &a, T s);
  static Matrix4<T> neg(const Matrix4<T> &a);
  static Matrix4<T> transpose(const Matrix4<T> &a);
  static Matrix4<T> inverse(const Matrix4<T> &a);
  static Matrix4<T> identity();
  static Matrix4<T> zero();
  static Matrix4<T> translate(T tx, T ty, T tz);
  static Matrix4<T> translate(const Vector3<T> &t);
  static Matrix4<T> scale(T sx, T sy, T sz);
  static Matrix4<T> scale(T s);
  static Matrix4<T> scale(const Vector3<T> &s);
  static Matrix4<T> rotateX(T radians);
  static Matrix4<T> rotateY(T radians);
  static Matrix4<T> rotateZ(T radians);
  static Matrix4<T> rotate(T radians, const Vector3<T> &axis);
  static Matrix4<T> perspective(T fovY, T aspect, T zNear,
                             T zFar);
  static Matrix4<T> orthographic(T left, T right, T bottom,
                              T top, T zNear, T zFar);
  static Matrix4<T> lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                        const Vector3<T> &up);

  static Vector3<T> transformPoint(const Matrix4<T> &m, const Vector3<T> &v);

  static T determinant(const Matrix4<T> &a);
  static T trace(const Matrix4<T> &a);
  static bool equals(const Matrix4<T> &a, const Matrix4<T> &b);
  static T *toArray(const Matrix4<T> &a);

  Matrix4<T> sum(const Matrix4<T> &o) const { inlining return Matrix4<T>::sum(*this, o); }
  Matrix4<T> sub(const Matrix4<T> &o) const { inlining return Matrix4<T>::sub(*this, o); }
  Matrix4<T> mul(const Matrix4<T> &o) const { inlining return Matrix4<T>::mul(*this, o); }
  Matrix4<T> mul(T s) const { inlining return Matrix4<T>::mul(*this, s); }
  Vector4<T> mul(const Vector4<T> &v) const { inlining return Matrix4<T>::mul(*this, v); }
  Matrix4<T> div(T s) const { inlining return Matrix4<T>::div(*this, s); }
  Matrix4<T> neg() const { inlining return Matrix4<T>::neg(*this); }
  Matrix4<T> transpose() const { inlining return Matrix4<T>::transpose(*this); }
  Matrix4<T> inverse() const { inlining return Matrix4<T>::inverse(*this); }

  Vector3<T> transformPoint(const Vector3<T> &v) const {
    return Matrix4<T>::transformPoint(*this, v);
  }

  T determinant() const { inlining return Matrix4<T>::determinant(*this); }
  T trace() const { inlining return Matrix4<T>::trace(*this); }
  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Matrix4<T> &o) const { return Matrix4<T>::equals(*this, o); }
  T *toArray() const { inlining return Matrix4<T>::toArray(*this); }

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
