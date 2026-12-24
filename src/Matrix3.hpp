#pragma once

#include "macro.h"

#include "Vector2.hpp"
#include "Vector3.hpp"

template <typename T>
class Matrix3 {
private:
  template_require_floating_point(T);
  int _order = Math::Matrix::DEFAULT;

public:
  T m00 = 1.0, m01 = 0.0, m02 = 0.0;
  T m10 = 0.0, m11 = 1.0, m12 = 0.0;
  T m20 = 0.0, m21 = 0.0, m22 = 1.0;

  Matrix3() = default;
  Matrix3(T m00_, T m01_, T m02_, T m10_, T m11_,
          T m12_, T m20_, T m21_, T m22_);

  static void __sum(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out);
  static void __sub(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out);
  static void __mul(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out);
  static void __mul(const Matrix3<T> &a, T s, Matrix3<T> &out);
  static void __mul(const Matrix3<T> &a, const Vector3<T> &v, Vector3<T> &out);
  static void __mul(const Matrix3<T> &a, const Vector2<T> &v, Vector2<T> &out);
  static void __div(const Matrix3<T> &a, T s, Matrix3<T> &out);
  static void __neg(const Matrix3<T> &a, Matrix3<T> &out);
  static void __transpose(const Matrix3<T> &a, Matrix3<T> &out);
  static void __inverse(const Matrix3<T> &a, Matrix3<T> &out);
  static void __identity(Matrix3<T> &out);
  static void __zero(Matrix3<T> &out);
  static void __translate(T tx, T ty, Matrix3<T> &out);
  static void __translate(const Vector2<T> &t, Matrix3<T> &out);
  static void __rotateX(T radians, Matrix3<T> &out);
  static void __rotateY(T radians, Matrix3<T> &out);
  static void __rotateZ(T radians, Matrix3<T> &out);
  static void __scale(T sx, T sy, T sz, Matrix3<T> &out);
  static void __scale(T sx, T sy, Matrix3<T> &out);
  static void __scale(T s, Matrix3<T> &out);
  static void __scale(const Vector2<T> &s, Matrix3<T> &out);
  static void __scale(const Vector3<T> &s, Matrix3<T> &out);

  static void __transformDirection(const Matrix3<T> &m, const Vector3<T> &v,
                                  Vector3<T> &out);
  static void __transformNormal(const Matrix3<T> &m, const Vector3<T> &v,
                               Vector3<T> &out);

  static void __determinant(const Matrix3<T> &a, T &out);
  static void __trace(const Matrix3<T> &a, T &out);
  static void __equals(const Matrix3<T> &a, const Matrix3<T> &b, bool &out);
  static void __toArray(const Matrix3<T> &a, T *arr);

  static Matrix3<T> _sum(const Matrix3<T> &a, const Matrix3<T> &b);
  static Matrix3<T> _sub(const Matrix3<T> &a, const Matrix3<T> &b);
  static Matrix3<T> _mul(const Matrix3<T> &a, const Matrix3<T> &b);
  static Matrix3<T> _mul(const Matrix3<T> &a, T s);
  static Vector3<T> _mul(const Matrix3<T> &a, const Vector3<T> &v);
  static Vector2<T> _mul(const Matrix3<T> &a, const Vector2<T> &v);
  static Matrix3<T> _div(const Matrix3<T> &a, T s);
  static Matrix3<T> _neg(const Matrix3<T> &a);
  static Matrix3<T> _transpose(const Matrix3<T> &a);
  static Matrix3<T> _inverse(const Matrix3<T> &a);
  static Matrix3<T> _identity();
  static Matrix3<T> _zero();
  static Matrix3<T> _translate(T tx, T ty);
  static Matrix3<T> _translate(const Vector2<T> &t);
  static Matrix3<T> _rotateX(T radians);
  static Matrix3<T> _rotateY(T radians);
  static Matrix3<T> _rotateZ(T radians);
  static Matrix3<T> _scale(T sx, T sy, T sz);
  static Matrix3<T> _scale(T sx, T sy);
  static Matrix3<T> _scale(T s);
  static Matrix3<T> _scale(const Vector2<T> &s);
  static Matrix3<T> _scale(const Vector3<T> &s);

  static Vector3<T> _transformDirection(const Matrix3<T> &m, const Vector3<T> &v);
  static Vector3<T> _transformNormal(const Matrix3<T> &m, const Vector3<T> &v);

  static T _determinant(const Matrix3<T> &a);
  static T _trace(const Matrix3<T> &a);
  static bool _equals(const Matrix3<T> &a, const Matrix3<T> &b);
  static T *_toArray(const Matrix3<T> &a);

  Matrix3<T> sum(const Matrix3<T> &o) const { inlining return Matrix3<T>::_sum(*this, o); }
  Matrix3<T> sub(const Matrix3<T> &o) const { inlining return Matrix3<T>::_sub(*this, o); }
  Matrix3<T> mul(const Matrix3<T> &o) const { inlining return Matrix3<T>::_mul(*this, o); }
  Matrix3<T> mul(T s) const { inlining return Matrix3<T>::_mul(*this, s); }
  Vector3<T> mul(const Vector3<T> &v) const { inlining return Matrix3<T>::_mul(*this, v); }
  Vector2<T> mul(const Vector2<T> &v) const { inlining return Matrix3<T>::_mul(*this, v); }
  Matrix3<T> div(T s) const { inlining return Matrix3<T>::_div(*this, s); }
  Matrix3<T> neg() const { inlining return Matrix3<T>::_neg(*this); }
  Matrix3<T> transpose() const { inlining return Matrix3<T>::_transpose(*this); }
  Matrix3<T> inverse() const { inlining return Matrix3<T>::_inverse(*this); }

  Vector3<T> transformDirection(const Vector3<T> &v) const {
    return Matrix3<T>::_transformDirection(*this, v);
  }
  Vector3<T> transformNormal(const Vector3<T> &v) const {
    return Matrix3<T>::_transformNormal(*this, v);
  }

  T determinant() const { inlining return Matrix3<T>::_determinant(*this); }
  T trace() const { inlining return Matrix3<T>::_trace(*this); }
  void setOrder(int order) { _order = order; }
  int getOrder() const { return _order; }
  bool equals(const Matrix3<T> &o) const { return Matrix3<T>::_equals(*this, o); }
  T *toArray() const { inlining return Matrix3<T>::_toArray(*this); }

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
