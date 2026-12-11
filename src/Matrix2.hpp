#pragma once

#include "macro.h"
#include <type_traits>

#include "Math.hpp"
#include "Vector2.hpp"

template <typename T>
class Matrix2 final {

private:
  static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type");
  int _order = Math::Matrix::DEFAULT;

public:
  T m00 = 1.0, m01 = 0.0;
  T m10 = 0.0, m11 = 1.0;

  Matrix2() = default;
  Matrix2(T m00_, T m01_, T m10_, T m11_);

  static void _sum(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out);
  static void _sub(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out);
  static void _mul(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out);
  static void _mul(const Matrix2<T> &a, T s, Matrix2<T> &out);
  static void _mul(const Matrix2<T> &a, const Vector2<T> &v, Vector2<T> &out);
  static void _div(const Matrix2<T> &a, T s, Matrix2<T> &out);
  static void _neg(const Matrix2<T> &a, Matrix2<T> &out);
  static void _transpose(const Matrix2<T> &a, Matrix2<T> &out);
  static void _inverse(const Matrix2<T> &a, Matrix2<T> &out);
  static void _identity(Matrix2<T> &out);
  static void _zero(Matrix2<T> &out);
  static void _rotate(T radians, Matrix2<T> &out);
  static void _scale(T sx, T sy, Matrix2<T> &out);
  static void _scale(T s, Matrix2<T> &out);

  static void _determinant(const Matrix2<T> &a, T &out);
  static void _trace(const Matrix2<T> &a, T &out);

  static void _equals(const Matrix2<T> &a, const Matrix2<T> &b, bool &out);
  static void _toArray(const Matrix2<T> &a, T *arr);

  static Matrix2<T> sum(const Matrix2<T> &a, const Matrix2<T> &b);
  static Matrix2<T> sub(const Matrix2<T> &a, const Matrix2<T> &b);
  static Matrix2<T> mul(const Matrix2<T> &a, const Matrix2<T> &b);
  static Matrix2<T> mul(const Matrix2<T> &a, T s);
  static Vector2<T> mul(const Matrix2<T> &a, const Vector2<T> &v);
  static Matrix2<T> div(const Matrix2<T> &a, T s);
  static Matrix2<T> neg(const Matrix2<T> &a);
  static Matrix2<T> transpose(const Matrix2<T> &a);
  static Matrix2<T> inverse(const Matrix2<T> &a);
  static Matrix2<T> identity();
  static Matrix2<T> zero();
  static Matrix2<T> rotate(T radians);
  static Matrix2<T> scale(T sx, T sy);
  static Matrix2<T> scale(T s);

  static T determinant(const Matrix2<T> &a);
  static T trace(const Matrix2<T> &a);

  static bool equals(const Matrix2<T> &a, const Matrix2<T> &b);
  static T *toArray(const Matrix2<T> &a);

  Matrix2<T> sum(const Matrix2<T> &o) const { inlining return Matrix2<T>::sum(*this, o); }
  Matrix2<T> sub(const Matrix2<T> &o) const { inlining return Matrix2<T>::sub(*this, o); }
  Matrix2<T> mul(const Matrix2<T> &o) const { inlining return Matrix2<T>::mul(*this, o); }
  Matrix2<T> mul(T s) const { inlining return Matrix2<T>::mul(*this, s); }
  Vector2<T> mul(const Vector2<T> &v) const { inlining return Matrix2<T>::mul(*this, v); }
  Matrix2<T> div(T s) const { inlining return Matrix2<T>::div(*this, s); }
  Matrix2<T> neg() const { inlining return Matrix2<T>::neg(*this); }
  Matrix2<T> transpose() const { inlining return Matrix2<T>::transpose(*this); }
  Matrix2<T> inverse() const { inlining return Matrix2<T>::inverse(*this); }

  T determinant() const { inlining return Matrix2<T>::determinant(*this); }
  T trace() const { inlining return Matrix2<T>::trace(*this); }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Matrix2<T> &a) const { inlining return Matrix2<T>::equals(*this, a); }
  T *toArray() const { inlining return Matrix2<T>::toArray(*this); }

  Matrix2<T> operator+(const Matrix2<T> &o) const;
  Matrix2<T> operator-(const Matrix2<T> &o) const;
  Matrix2<T> operator*(const Matrix2<T> &o) const;
  Matrix2<T> operator*(T s) const;
  Vector2<T> operator*(const Vector2<T> &v) const;
  Matrix2<T> operator/(T s) const;
  Matrix2<T> operator-() const;

  Matrix2<T> &operator+=(const Matrix2<T> &o);
  Matrix2<T> &operator-=(const Matrix2<T> &o);
  Matrix2<T> &operator*=(const Matrix2<T> &o);
  Matrix2<T> &operator*=(T s);
  Matrix2<T> &operator/=(T s);

  bool operator==(const Matrix2<T> &o) const;
  bool operator!=(const Matrix2<T> &o) const;
};

template <typename T>
Matrix2<T> operator*(T s, const Matrix2<T> &m) { return m * s; }


using Matrix2F = Matrix2<float>;
using Matrix2D = Matrix2<double>;

#include "Matrix2.tpp"
