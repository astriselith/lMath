#pragma once

#include "macro.h"

#include "Math.hpp"
#include "Vector2.hpp"

template <typename T>
class Matrix2 final {

private:
  template_require_floating_point(T);
  int _order = Math::Matrix::DEFAULT;

public:
  T m00 = 1.0, m01 = 0.0;
  T m10 = 0.0, m11 = 1.0;

  Matrix2() = default;
  Matrix2(T m00_, T m01_, T m10_, T m11_);

  static void __sum(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out);
  static void __sub(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out);
  static void __mul(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out);
  static void __mul(const Matrix2<T> &a, T s, Matrix2<T> &out);
  static void __mul(const Matrix2<T> &a, const Vector2<T> &v, Vector2<T> &out);
  static void __div(const Matrix2<T> &a, T s, Matrix2<T> &out);
  static void __neg(const Matrix2<T> &a, Matrix2<T> &out);
  static void __transpose(const Matrix2<T> &a, Matrix2<T> &out);

  static void __inverse(const Matrix2<T> &a, Matrix2<T> &out);
  static void __identity(Matrix2<T> &out);
  static void __zero(Matrix2<T> &out);
  static void __rotate(T radians, Matrix2<T> &out);
  static void __scale(T sx, T sy, Matrix2<T> &out);
  static void __scale(T s, Matrix2<T> &out);

  static void __determinant(const Matrix2<T> &a, T &out);
  static void __trace(const Matrix2<T> &a, T &out);

  static void __equals(const Matrix2<T> &a, const Matrix2<T> &b, bool &out);
  static void __toArray(const Matrix2<T> &a, T *arr);

  static Matrix2<T> _sum(const Matrix2<T> &a, const Matrix2<T> &b);
  static Matrix2<T> _sub(const Matrix2<T> &a, const Matrix2<T> &b);
  static Matrix2<T> _mul(const Matrix2<T> &a, const Matrix2<T> &b);
  static Matrix2<T> _mul(const Matrix2<T> &a, T s);
  static Vector2<T> _mul(const Matrix2<T> &a, const Vector2<T> &v);
  static Matrix2<T> _div(const Matrix2<T> &a, T s);
  static Matrix2<T> _neg(const Matrix2<T> &a);
  static Matrix2<T> _transpose(const Matrix2<T> &a);
  static Matrix2<T> _inverse(const Matrix2<T> &a);
  static Matrix2<T> _identity();
  static Matrix2<T> _zero();
  static Matrix2<T> _rotate(T radians);
  static Matrix2<T> _scale(T sx, T sy);
  static Matrix2<T> _scale(T s);

  static T _determinant(const Matrix2<T> &a);
  static T _trace(const Matrix2<T> &a);

  static bool _equals(const Matrix2<T> &a, const Matrix2<T> &b);
  static T *_toArray(const Matrix2<T> &a);

  Matrix2<T> sum(const Matrix2<T> &o) const { inlining return Matrix2<T>::_sum(*this, o); }
  Matrix2<T> sub(const Matrix2<T> &o) const { inlining return Matrix2<T>::_sub(*this, o); }
  Matrix2<T> mul(const Matrix2<T> &o) const { inlining return Matrix2<T>::_mul(*this, o); }
  Matrix2<T> mul(T s) const { inlining return Matrix2<T>::_mul(*this, s); }
  Vector2<T> mul(const Vector2<T> &v) const { inlining return Matrix2<T>::_mul(*this, v); }
  Matrix2<T> div(T s) const { inlining return Matrix2<T>::_div(*this, s); }
  Matrix2<T> neg() const { inlining return Matrix2<T>::_neg(*this); }
  Matrix2<T> transpose() const { inlining return Matrix2<T>::_transpose(*this); }
  Matrix2<T> inverse() const { inlining return Matrix2<T>::_inverse(*this); }

  T determinant() const { inlining return Matrix2<T>::_determinant(*this); }
  T trace() const { inlining return Matrix2<T>::_trace(*this); }

  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Matrix2<T> &a) const { inlining return Matrix2<T>::_equals(*this, a); }
  T *toArray() const { inlining return Matrix2<T>::_toArray(*this); }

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
