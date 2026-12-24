#pragma once

#include "Matrix2.hpp"

#include "Math.hpp"

template <typename T>
Matrix2<T>::Matrix2(T m00_, T m01_, T m10_, T m11_)
    : m00(m00_), m01(m01_), m10(m10_), m11(m11_) {}

template <typename T>
void Matrix2<T>::__sum(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out) {
  out.m00 = a.m00 + b.m00;
  out.m01 = a.m01 + b.m01;
  out.m10 = a.m10 + b.m10;
  out.m11 = a.m11 + b.m11;
}

template <typename T>
void Matrix2<T>::__sub(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out) {
  out.m00 = a.m00 - b.m00;
  out.m01 = a.m01 - b.m01;
  out.m10 = a.m10 - b.m10;
  out.m11 = a.m11 - b.m11;
}

template <typename T>
void Matrix2<T>::__mul(const Matrix2<T> &a, const Matrix2<T> &b, Matrix2<T> &out) {
  T r00 = a.m00 * b.m00 + a.m10 * b.m01;
  T r01 = a.m01 * b.m00 + a.m11 * b.m01;
  T r10 = a.m00 * b.m10 + a.m10 * b.m11;
  T r11 = a.m01 * b.m10 + a.m11 * b.m11;
  out.m00 = r00;
  out.m01 = r01;
  out.m10 = r10;
  out.m11 = r11;
}

template <typename T>
void Matrix2<T>::__mul(const Matrix2<T> &a, T s, Matrix2<T> &out) {
  out.m00 = a.m00 * s;
  out.m01 = a.m01 * s;
  out.m10 = a.m10 * s;
  out.m11 = a.m11 * s;
}

template <typename T>
void Matrix2<T>::__mul(const Matrix2<T> &a, const Vector2<T> &v, Vector2<T> &out) {
  T rx = a.m00 * v.x + a.m01 * v.y;
  T ry = a.m10 * v.x + a.m11 * v.y;
  out.x = rx;
  out.y = ry;
}

template <typename T>
void Matrix2<T>::__div(const Matrix2<T> &a, T s, Matrix2<T> &out) {
  out.m00 = a.m00 / s;
  out.m01 = a.m01 / s;
  out.m10 = a.m10 / s;
  out.m11 = a.m11 / s;
}

template <typename T>
void Matrix2<T>::__neg(const Matrix2<T> &a, Matrix2<T> &out) {
  out.m00 = -a.m00;
  out.m01 = -a.m01;
  out.m10 = -a.m10;
  out.m11 = -a.m11;
}

template <typename T>
void Matrix2<T>::__transpose(const Matrix2<T> &a, Matrix2<T> &out) {
  out.m00 = a.m00;
  out.m01 = a.m10;
  out.m10 = a.m01;
  out.m11 = a.m11;
}

template <typename T>
void Matrix2<T>::__inverse(const Matrix2<T> &a, Matrix2<T> &out) {
  T det;
  inlining Matrix2<T>::__determinant(a, det);
  if (det == 0.0) {
    inlining Matrix2<T>::__identity(out);
    return;
  }
  T inv = 1.0 / det;
  out.m00 = a.m11 * inv;
  out.m01 = -a.m01 * inv;
  out.m10 = -a.m10 * inv;
  out.m11 = a.m00 * inv;
}

template <typename T>
void Matrix2<T>::__identity(Matrix2<T> &out) {
  out.m00 = 1.0;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = 1.0;
}

template <typename T>
void Matrix2<T>::__zero(Matrix2<T> &out) {
  out.m00 = 0.0;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = 0.0;
}

template <typename T>
void Matrix2<T>::__rotate(T radians, Matrix2<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  out.m00 = c;
  out.m01 = -s;
  out.m10 = s;
  out.m11 = c;
}

template <typename T>
void Matrix2<T>::__scale(T sx, T sy, Matrix2<T> &out) {
  out.m00 = sx;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = sy;
}

template <typename T>
void Matrix2<T>::__scale(T s, Matrix2<T> &out) {
  out.m00 = s;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = s;
}

template <typename T>
void Matrix2<T>::__determinant(const Matrix2<T> &a, T &out) {
  out = a.m00 * a.m11 - a.m01 * a.m10;
}

template <typename T>
void Matrix2<T>::__trace(const Matrix2<T> &a, T &out) { out = a.m00 + a.m11; }

template <typename T>
void Matrix2<T>::__equals(const Matrix2<T> &a, const Matrix2<T> &b, bool &out) {
  out = (a.m00 == b.m00) && (a.m01 == b.m01) && (a.m10 == b.m10) &&
        (a.m11 == b.m11);
}

template <typename T>
void Matrix2<T>::__toArray(const Matrix2<T> &a, T *arr) {
  int order =
      a._order == Math::Matrix::DEFAULT ? Math::Matrix::COLUMN_MAJOR : a._order;
  if (order == Math::Matrix::ROW_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m01;
    arr[2] = a.m10;
    arr[3] = a.m11;
  } else if (order == Math::Matrix::COLUMN_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m10;
    arr[2] = a.m01;
    arr[3] = a.m11;
  }
}

template <typename T>
Matrix2<T> Matrix2<T>::_sum(const Matrix2<T> &a, const Matrix2<T> &b) {
  Matrix2<T> out;
  inlining Matrix2<T>::__sum(a, b, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_sub(const Matrix2<T> &a, const Matrix2<T> &b) {
  Matrix2<T> out;
  inlining Matrix2<T>::__sub(a, b, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_mul(const Matrix2<T> &a, const Matrix2<T> &b) {
  Matrix2<T> out;
  inlining Matrix2<T>::__mul(a, b, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_mul(const Matrix2<T> &a, T s) {
  Matrix2<T> out;
  inlining Matrix2<T>::__mul(a, s, out);
  return out;
}

template <typename T>
Vector2<T> Matrix2<T>::_mul(const Matrix2<T> &a, const Vector2<T> &v) {
  Vector2<T> out;
  inlining Matrix2<T>::__mul(a, v, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_div(const Matrix2<T> &a, T s) {
  Matrix2<T> out;
  inlining Matrix2<T>::__div(a, s, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_neg(const Matrix2<T> &a) {
  Matrix2<T> out;
  inlining Matrix2<T>::__neg(a, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_transpose(const Matrix2<T> &a) {
  Matrix2<T> out;
  inlining Matrix2<T>::__transpose(a, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_inverse(const Matrix2<T> &a) {
  Matrix2<T> out;
  inlining Matrix2<T>::__inverse(a, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_identity() {
  Matrix2<T> out;
  inlining Matrix2<T>::__identity(out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_zero() {
  Matrix2<T> out;
  inlining Matrix2<T>::__zero(out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_rotate(T radians) {
  Matrix2<T> out;
  inlining Matrix2<T>::__rotate(radians, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_scale(T sx, T sy) {
  Matrix2<T> out;
  inlining Matrix2<T>::__scale(sx, sy, out);
  return out;
}

template <typename T>
Matrix2<T> Matrix2<T>::_scale(T s) {
  Matrix2<T> out;
  inlining Matrix2<T>::__scale(s, out);
  return out;
}

template <typename T>
T Matrix2<T>::_determinant(const Matrix2<T> &a) {
  T out;
  inlining Matrix2<T>::__determinant(a, out);
  return out;
}

template <typename T>
T Matrix2<T>::_trace(const Matrix2<T> &a) {
  T out;
  inlining Matrix2<T>::__trace(a, out);
  return out;
}

template <typename T>
bool Matrix2<T>::_equals(const Matrix2<T> &a, const Matrix2<T> &b) {
  bool out = false;
  inlining Matrix2<T>::__equals(a, b, out);
  return out;
}

template <typename T>
T *Matrix2<T>::_toArray(const Matrix2<T> &a) {
  T *arr = new T[4];
  inlining Matrix2<T>::__toArray(a, arr);
  return arr;
}

template <typename T>
Matrix2<T> Matrix2<T>::operator+(const Matrix2<T> &o) const {
  inlining return Matrix2<T>::_sum(*this, o);
}
template <typename T>
Matrix2<T> Matrix2<T>::operator-(const Matrix2<T> &o) const {
  inlining return Matrix2<T>::_sub(*this, o);
}
template <typename T>
Matrix2<T> Matrix2<T>::operator*(const Matrix2<T> &o) const {
  inlining return Matrix2<T>::_mul(*this, o);
}
template <typename T>
Matrix2<T> Matrix2<T>::operator*(T s) const {
  inlining return Matrix2<T>::_mul(*this, s);
}
template <typename T>
Vector2<T> Matrix2<T>::operator*(const Vector2<T> &v) const {
  inlining return Matrix2<T>::_mul(*this, v);
}
template <typename T>
Matrix2<T> Matrix2<T>::operator/(T s) const {
  inlining return Matrix2<T>::_div(*this, s);
}
template <typename T>
Matrix2<T> Matrix2<T>::operator-() const { inlining return Matrix2<T>::_neg(*this); }

template <typename T>
Matrix2<T> &Matrix2<T>::operator+=(const Matrix2<T> &o) {
  inlining Matrix2<T>::__sum(*this, o, *this);
  return *this;
}

template <typename T>
Matrix2<T> &Matrix2<T>::operator-=(const Matrix2<T> &o) {
  inlining Matrix2<T>::__sub(*this, o, *this);
  return *this;
}

template <typename T>
Matrix2<T> &Matrix2<T>::operator*=(const Matrix2<T> &o) {
  inlining Matrix2<T>::__mul(*this, o, *this);
  return *this;
}

template <typename T>
Matrix2<T> &Matrix2<T>::operator*=(T s) {
  inlining Matrix2<T>::__mul(*this, s, *this);
  return *this;
}

template <typename T>
Matrix2<T> &Matrix2<T>::operator/=(T s) {
  inlining Matrix2<T>::__div(*this, s, *this);
  return *this;
}

template <typename T>
bool Matrix2<T>::operator==(const Matrix2<T> &o) const {
  inlining return Matrix2<T>::_equals(*this, o);
}

template <typename T>
bool Matrix2<T>::operator!=(const Matrix2<T> &o) const {
  inlining return !Matrix2<T>::_equals(*this, o);
}
