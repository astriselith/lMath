#pragma once

#include "macro.h"
#include <type_traits>

#include "Vector2.hpp"
#include "Vector3.hpp"

template <typename T>
class Matrix3 {
private:
  static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type");
  int _order = Math::Matrix::DEFAULT;

public:
  T m00 = 1.0, m01 = 0.0, m02 = 0.0;
  T m10 = 0.0, m11 = 1.0, m12 = 0.0;
  T m20 = 0.0, m21 = 0.0, m22 = 1.0;

  Matrix3() = default;
  Matrix3(T m00_, T m01_, T m02_, T m10_, T m11_,
          T m12_, T m20_, T m21_, T m22_);

  static void _sum(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out);
  static void _sub(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out);
  static void _mul(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out);
  static void _mul(const Matrix3<T> &a, T s, Matrix3<T> &out);
  static void _mul(const Matrix3<T> &a, const Vector3<T> &v, Vector3<T> &out);
  static void _mul(const Matrix3<T> &a, const Vector2<T> &v, Vector2<T> &out);
  static void _div(const Matrix3<T> &a, T s, Matrix3<T> &out);
  static void _neg(const Matrix3<T> &a, Matrix3<T> &out);
  static void _transpose(const Matrix3<T> &a, Matrix3<T> &out);
  static void _inverse(const Matrix3<T> &a, Matrix3<T> &out);
  static void _identity(Matrix3<T> &out);
  static void _zero(Matrix3<T> &out);
  static void _translate(T tx, T ty, Matrix3<T> &out);
  static void _translate(const Vector2<T> &t, Matrix3<T> &out);
  static void _rotateX(T radians, Matrix3<T> &out);
  static void _rotateY(T radians, Matrix3<T> &out);
  static void _rotateZ(T radians, Matrix3<T> &out);
  static void _scale(T sx, T sy, T sz, Matrix3<T> &out);
  static void _scale(T sx, T sy, Matrix3<T> &out);
  static void _scale(T s, Matrix3<T> &out);
  static void _scale(const Vector2<T> &s, Matrix3<T> &out);
  static void _scale(const Vector3<T> &s, Matrix3<T> &out);

  static void _transformDirection(const Matrix3<T> &m, const Vector3<T> &v,
                                  Vector3<T> &out);
  static void _transformNormal(const Matrix3<T> &m, const Vector3<T> &v,
                               Vector3<T> &out);

  static void _determinant(const Matrix3<T> &a, T &out);
  static void _trace(const Matrix3<T> &a, T &out);
  static void _equals(const Matrix3<T> &a, const Matrix3<T> &b, bool &out);
  static void _toArray(const Matrix3<T> &a, T *arr);

  static Matrix3<T> sum(const Matrix3<T> &a, const Matrix3<T> &b);
  static Matrix3<T> sub(const Matrix3<T> &a, const Matrix3<T> &b);
  static Matrix3<T> mul(const Matrix3<T> &a, const Matrix3<T> &b);
  static Matrix3<T> mul(const Matrix3<T> &a, T s);
  static Vector3<T> mul(const Matrix3<T> &a, const Vector3<T> &v);
  static Vector2<T> mul(const Matrix3<T> &a, const Vector2<T> &v);
  static Matrix3<T> div(const Matrix3<T> &a, T s);
  static Matrix3<T> neg(const Matrix3<T> &a);
  static Matrix3<T> transpose(const Matrix3<T> &a);
  static Matrix3<T> inverse(const Matrix3<T> &a);
  static Matrix3<T> identity();
  static Matrix3<T> zero();
  static Matrix3<T> translate(T tx, T ty);
  static Matrix3<T> translate(const Vector2<T> &t);
  static Matrix3<T> rotateX(T radians);
  static Matrix3<T> rotateY(T radians);
  static Matrix3<T> rotateZ(T radians);
  static Matrix3<T> scale(T sx, T sy, T sz);
  static Matrix3<T> scale(T sx, T sy);
  static Matrix3<T> scale(T s);
  static Matrix3<T> scale(const Vector2<T> &s);
  static Matrix3<T> scale(const Vector3<T> &s);

  static Vector3<T> transformDirection(const Matrix3<T> &m, const Vector3<T> &v);
  static Vector3<T> transformNormal(const Matrix3<T> &m, const Vector3<T> &v);

  static T determinant(const Matrix3<T> &a);
  static T trace(const Matrix3<T> &a);
  static bool equals(const Matrix3<T> &a, const Matrix3<T> &b);
  static T *toArray(const Matrix3<T> &a);

  Matrix3<T> sum(const Matrix3<T> &o) const { inlining return Matrix3<T>::sum(*this, o); }
  Matrix3<T> sub(const Matrix3<T> &o) const { inlining return Matrix3<T>::sub(*this, o); }
  Matrix3<T> mul(const Matrix3<T> &o) const { inlining return Matrix3<T>::mul(*this, o); }
  Matrix3<T> mul(T s) const { inlining return Matrix3<T>::mul(*this, s); }
  Vector3<T> mul(const Vector3<T> &v) const { inlining return Matrix3<T>::mul(*this, v); }
  Vector2<T> mul(const Vector2<T> &v) const { inlining return Matrix3<T>::mul(*this, v); }
  Matrix3<T> div(T s) const { inlining return Matrix3<T>::div(*this, s); }
  Matrix3<T> neg() const { inlining return Matrix3<T>::neg(*this); }
  Matrix3<T> transpose() const { inlining return Matrix3<T>::transpose(*this); }
  Matrix3<T> inverse() const { inlining return Matrix3<T>::inverse(*this); }

  Vector3<T> transformDirection(const Vector3<T> &v) const {
    return Matrix3<T>::transformDirection(*this, v);
  }
  Vector3<T> transformNormal(const Vector3<T> &v) const {
    return Matrix3<T>::transformNormal(*this, v);
  }

  T determinant() const { inlining return Matrix3<T>::determinant(*this); }
  T trace() const { inlining return Matrix3<T>::trace(*this); }
  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Matrix3<T> &o) const { return Matrix3<T>::equals(*this, o); }
  T *toArray() const { inlining return Matrix3<T>::toArray(*this); }

  Matrix3<T> operator+(const Matrix3<T> &o) const;
  Matrix3<T> operator-(const Matrix3<T> &o) const;
  Matrix3<T> operator*(const Matrix3<T> &o) const;
  Matrix3<T> operator*(T s) const;
  Vector3<T> operator*(const Vector3<T> &v) const;
  Vector2<T> operator*(const Vector2<T> &v) const;
  Matrix3<T> operator/(T s) const;
  Matrix3<T> operator-() const;

  Matrix3<T> &operator+=(const Matrix3<T> &o);
  Matrix3<T> &operator-=(const Matrix3<T> &o);
  Matrix3<T> &operator*=(const Matrix3<T> &o);
  Matrix3<T> &operator*=(T s);
  Matrix3<T> &operator/=(T s);

  bool operator==(const Matrix3<T> &o) const;
  bool operator!=(const Matrix3<T> &o) const;
};

template <typename T>
Matrix3<T> operator*(T s, const Matrix3<T> &m) { return m * s; }


using Matrix3F = Matrix3<float>;
using Matrix3D = Matrix3<double>;

#include "Matrix3.tpp"
