#pragma once

#include "Matrix3.hpp"

template <typename T>
Matrix3<T>::Matrix3(T m00_, T m01_, T m02_, T m10_,
                 T m11_, T m12_, T m20_, T m21_,
                 T m22_)
    : m00(m00_), m01(m01_), m02(m02_), m10(m10_), m11(m11_), m12(m12_),
      m20(m20_), m21(m21_), m22(m22_) {}

template <typename T>
void Matrix3<T>::__sum(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out) {
  out.m00 = a.m00 + b.m00;
  out.m01 = a.m01 + b.m01;
  out.m02 = a.m02 + b.m02;
  out.m10 = a.m10 + b.m10;
  out.m11 = a.m11 + b.m11;
  out.m12 = a.m12 + b.m12;
  out.m20 = a.m20 + b.m20;
  out.m21 = a.m21 + b.m21;
  out.m22 = a.m22 + b.m22;
}

template <typename T>
void Matrix3<T>::__sub(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out) {
  out.m00 = a.m00 - b.m00;
  out.m01 = a.m01 - b.m01;
  out.m02 = a.m02 - b.m02;
  out.m10 = a.m10 - b.m10;
  out.m11 = a.m11 - b.m11;
  out.m12 = a.m12 - b.m12;
  out.m20 = a.m20 - b.m20;
  out.m21 = a.m21 - b.m21;
  out.m22 = a.m22 - b.m22;
}

template <typename T>
void Matrix3<T>::__mul(const Matrix3<T> &a, const Matrix3<T> &b, Matrix3<T> &out) {
  T r00 = a.m00 * b.m00 + a.m01 * b.m10 + a.m02 * b.m20;
  T r01 = a.m00 * b.m01 + a.m01 * b.m11 + a.m02 * b.m21;
  T r02 = a.m00 * b.m02 + a.m01 * b.m12 + a.m02 * b.m22;
  T r10 = a.m10 * b.m00 + a.m11 * b.m10 + a.m12 * b.m20;
  T r11 = a.m10 * b.m01 + a.m11 * b.m11 + a.m12 * b.m21;
  T r12 = a.m10 * b.m02 + a.m11 * b.m12 + a.m12 * b.m22;
  T r20 = a.m20 * b.m00 + a.m21 * b.m10 + a.m22 * b.m20;
  T r21 = a.m20 * b.m01 + a.m21 * b.m11 + a.m22 * b.m21;
  T r22 = a.m20 * b.m02 + a.m21 * b.m12 + a.m22 * b.m22;
  out.m00 = r00;
  out.m01 = r01;
  out.m02 = r02;
  out.m10 = r10;
  out.m11 = r11;
  out.m12 = r12;
  out.m20 = r20;
  out.m21 = r21;
  out.m22 = r22;
}

template <typename T>
void Matrix3<T>::__mul(const Matrix3<T> &a, T s, Matrix3<T> &out) {
  out.m00 = a.m00 * s;
  out.m01 = a.m01 * s;
  out.m02 = a.m02 * s;
  out.m10 = a.m10 * s;
  out.m11 = a.m11 * s;
  out.m12 = a.m12 * s;
  out.m20 = a.m20 * s;
  out.m21 = a.m21 * s;
  out.m22 = a.m22 * s;
}

template <typename T>
void Matrix3<T>::__mul(const Matrix3<T> &a, const Vector3<T> &v, Vector3<T> &out) {
  T rx = a.m00 * v.x + a.m01 * v.y + a.m02 * v.z;
  T ry = a.m10 * v.x + a.m11 * v.y + a.m12 * v.z;
  T rz = a.m20 * v.x + a.m21 * v.y + a.m22 * v.z;
  out.x = rx;
  out.y = ry;
  out.z = rz;
}

template <typename T>
void Matrix3<T>::__mul(const Matrix3<T> &a, const Vector2<T> &v, Vector2<T> &out) {
  T rx = a.m00 * v.x + a.m01 * v.y + a.m02;
  T ry = a.m10 * v.x + a.m11 * v.y + a.m12;
  out.x = rx;
  out.y = ry;
}

template <typename T>
void Matrix3<T>::__div(const Matrix3<T> &a, T s, Matrix3<T> &out) {
  out.m00 = a.m00 / s;
  out.m01 = a.m01 / s;
  out.m02 = a.m02 / s;
  out.m10 = a.m10 / s;
  out.m11 = a.m11 / s;
  out.m12 = a.m12 / s;
  out.m20 = a.m20 / s;
  out.m21 = a.m21 / s;
  out.m22 = a.m22 / s;
}

template <typename T>
void Matrix3<T>::__neg(const Matrix3<T> &a, Matrix3<T> &out) {
  out.m00 = -a.m00;
  out.m01 = -a.m01;
  out.m02 = -a.m02;
  out.m10 = -a.m10;
  out.m11 = -a.m11;
  out.m12 = -a.m12;
  out.m20 = -a.m20;
  out.m21 = -a.m21;
  out.m22 = -a.m22;
}

template <typename T>
void Matrix3<T>::__transpose(const Matrix3<T> &a, Matrix3<T> &out) {
  out.m00 = a.m00;
  out.m01 = a.m10;
  out.m02 = a.m20;
  out.m10 = a.m01;
  out.m11 = a.m11;
  out.m12 = a.m21;
  out.m20 = a.m02;
  out.m21 = a.m12;
  out.m22 = a.m22;
}

template <typename T>
void Matrix3<T>::__inverse(const Matrix3<T> &a, Matrix3<T> &out) {
  T det;
  inlining Matrix3<T>::__determinant(a, det);
  if (det == 0.0) {
    inlining Matrix3<T>::__identity(out);
    return;
  }
  T inv = 1.0 / det;
  out.m00 = (a.m11 * a.m22 - a.m12 * a.m21) * inv;
  out.m01 = (a.m02 * a.m21 - a.m01 * a.m22) * inv;
  out.m02 = (a.m01 * a.m12 - a.m02 * a.m11) * inv;
  out.m10 = (a.m12 * a.m20 - a.m10 * a.m22) * inv;
  out.m11 = (a.m00 * a.m22 - a.m02 * a.m20) * inv;
  out.m12 = (a.m02 * a.m10 - a.m00 * a.m12) * inv;
  out.m20 = (a.m10 * a.m21 - a.m11 * a.m20) * inv;
  out.m21 = (a.m01 * a.m20 - a.m00 * a.m21) * inv;
  out.m22 = (a.m00 * a.m11 - a.m01 * a.m10) * inv;
}

template <typename T>
void Matrix3<T>::__identity(Matrix3<T> &out) {
  out.m00 = 1.0;
  out.m01 = 0.0;
  out.m02 = 0.0;
  out.m10 = 0.0;
  out.m11 = 1.0;
  out.m12 = 0.0;
  out.m20 = 0.0;
  out.m21 = 0.0;
  out.m22 = 1.0;
}

template <typename T>
void Matrix3<T>::__zero(Matrix3<T> &out) {
  out.m00 = 0.0;
  out.m01 = 0.0;
  out.m02 = 0.0;
  out.m10 = 0.0;
  out.m11 = 0.0;
  out.m12 = 0.0;
  out.m20 = 0.0;
  out.m21 = 0.0;
  out.m22 = 0.0;
}

template <typename T>
void Matrix3<T>::__translate(T tx, T ty, Matrix3<T> &out) {
  inlining Matrix3<T>::__identity(out);
  out.m02 = tx;
  out.m12 = ty;
}

template <typename T>
void Matrix3<T>::__translate(const Vector2<T> &t, Matrix3<T> &out) {
  inlining Matrix3<T>::__translate(t.x, t.y, out);
}

template <typename T>
void Matrix3<T>::__rotateX(T radians, Matrix3<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  out.m00 = 1.0;
  out.m01 = 0.0;
  out.m02 = 0.0;
  out.m10 = 0.0;
  out.m11 = c;
  out.m12 = -s;
  out.m20 = 0.0;
  out.m21 = s;
  out.m22 = c;
}

template <typename T>
void Matrix3<T>::__rotateY(T radians, Matrix3<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  out.m00 = c;
  out.m01 = 0.0;
  out.m02 = s;
  out.m10 = 0.0;
  out.m11 = 1.0;
  out.m12 = 0.0;
  out.m20 = -s;
  out.m21 = 0.0;
  out.m22 = c;
}

template <typename T>
void Matrix3<T>::__rotateZ(T radians, Matrix3<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  out.m00 = c;
  out.m01 = -s;
  out.m02 = 0.0;
  out.m10 = s;
  out.m11 = c;
  out.m12 = 0.0;
  out.m20 = 0.0;
  out.m21 = 0.0;
  out.m22 = 1.0;
}

template <typename T>
void Matrix3<T>::__scale(T sx, T sy, T sz, Matrix3<T> &out) {
  out.m00 = sx;
  out.m01 = 0.0;
  out.m02 = 0.0;
  out.m10 = 0.0;
  out.m11 = sy;
  out.m12 = 0.0;
  out.m20 = 0.0;
  out.m21 = 0.0;
  out.m22 = sz;
}

template <typename T>
void Matrix3<T>::__scale(T sx, T sy, Matrix3<T> &out) {
  inlining Matrix3<T>::__scale(sx, sy, 1.0, out);
}

template <typename T>
void Matrix3<T>::__scale(T s, Matrix3<T> &out) { Matrix3<T>::__scale(s, s, s, out); }

template <typename T>
void Matrix3<T>::__scale(const Vector2<T> &s, Matrix3<T> &out) {
  inlining Matrix3<T>::__scale(s.x, s.y, out);
}

template <typename T>
void Matrix3<T>::__scale(const Vector3<T> &s, Matrix3<T> &out) {
  inlining Matrix3<T>::__scale(s.x, s.y, s.z, out);
}

template <typename T>
void Matrix3<T>::__transformDirection(const Matrix3<T> &m, const Vector3<T> &v,
                                  Vector3<T> &out) {
  out.x = m.m00 * v.x + m.m01 * v.y + m.m02 * v.z;
  out.y = m.m10 * v.x + m.m11 * v.y + m.m12 * v.z;
  out.z = m.m20 * v.x + m.m21 * v.y + m.m22 * v.z;
}

template <typename T>
void Matrix3<T>::__transformNormal(const Matrix3<T> &m, const Vector3<T> &v,
                               Vector3<T> &out) {
  Matrix3<T> inverse;
  Matrix3<T> normalMatrix;
  inlining Matrix3<T>::__inverse(m, inverse);
  inlining Matrix3<T>::__transpose(inverse, normalMatrix);
  inlining Matrix3<T>::__transformDirection(normalMatrix, v, out);
  T len = out.length();
  if (len > 0.0)
    out /= len;
}

template <typename T>
void Matrix3<T>::__determinant(const Matrix3<T> &a, T &out) {
  out = a.m00 * (a.m11 * a.m22 - a.m12 * a.m21) -
        a.m01 * (a.m10 * a.m22 - a.m12 * a.m20) +
        a.m02 * (a.m10 * a.m21 - a.m11 * a.m20);
}

template <typename T>
void Matrix3<T>::__trace(const Matrix3<T> &a, T &out) {
  out = a.m00 + a.m11 + a.m22;
}

template <typename T>
void Matrix3<T>::__equals(const Matrix3<T> &a, const Matrix3<T> &b, bool &out) {
  out = a.m00 == b.m00 && a.m01 == b.m01 && a.m02 == b.m02 &&
        a.m10 == b.m10 && a.m11 == b.m11 && a.m12 == b.m12 &&
        a.m20 == b.m20 && a.m21 == b.m21 && a.m22 == b.m22;
}

template <typename T>
void Matrix3<T>::__toArray(const Matrix3<T> &a, T *arr) {
  int order =
      a._order == Math::Matrix::DEFAULT ? Math::Matrix::COLUMN_MAJOR : a._order;

  if (order == Math::Matrix::ROW_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m01;
    arr[2] = a.m02;
    arr[3] = a.m10;
    arr[4] = a.m11;
    arr[5] = a.m12;
    arr[6] = a.m20;
    arr[7] = a.m21;
    arr[8] = a.m22;
  } else if (order == Math::Matrix::COLUMN_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m10;
    arr[2] = a.m20;
    arr[3] = a.m01;
    arr[4] = a.m11;
    arr[5] = a.m21;
    arr[6] = a.m02;
    arr[7] = a.m12;
    arr[8] = a.m22;
  }
}

template <typename T>
Matrix3<T> Matrix3<T>::_sum(const Matrix3<T> &a, const Matrix3<T> &b) {
  Matrix3<T> out;
  inlining Matrix3<T>::__sum(a, b, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_sub(const Matrix3<T> &a, const Matrix3<T> &b) {
  Matrix3<T> out;
  inlining Matrix3<T>::__sub(a, b, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_mul(const Matrix3<T> &a, const Matrix3<T> &b) {
  Matrix3<T> out;
  inlining Matrix3<T>::__mul(a, b, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_mul(const Matrix3<T> &a, T s) {
  Matrix3<T> out;
  inlining Matrix3<T>::__mul(a, s, out);
  return out;
}

template <typename T>
Vector3<T> Matrix3<T>::_mul(const Matrix3<T> &a, const Vector3<T> &v) {
  Vector3<T> out;
  inlining Matrix3<T>::__mul(a, v, out);
  return out;
}

template <typename T>
Vector2<T> Matrix3<T>::_mul(const Matrix3<T> &a, const Vector2<T> &v) {
  Vector2<T> out;
  inlining Matrix3<T>::__mul(a, v, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_div(const Matrix3<T> &a, T s) {
  Matrix3<T> out;
  inlining Matrix3<T>::__div(a, s, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_neg(const Matrix3<T> &a) {
  Matrix3<T> out;
  inlining Matrix3<T>::__neg(a, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_transpose(const Matrix3<T> &a) {
  Matrix3<T> out;
  inlining Matrix3<T>::__transpose(a, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_inverse(const Matrix3<T> &a) {
  Matrix3<T> out;
  inlining Matrix3<T>::__inverse(a, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_identity() {
  Matrix3<T> out;
  inlining Matrix3<T>::__identity(out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_zero() {
  Matrix3<T> out;
  inlining Matrix3<T>::__zero(out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_translate(T tx, T ty) {
  Matrix3<T> out;
  inlining Matrix3<T>::__translate(tx, ty, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_translate(const Vector2<T> &t) {
  Matrix3<T> out;
  inlining Matrix3<T>::__translate(t, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_rotateX(T radians) {
  Matrix3<T> out;
  inlining Matrix3<T>::__rotateX(radians, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_rotateY(T radians) {
  Matrix3<T> out;
  inlining Matrix3<T>::__rotateY(radians, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_rotateZ(T radians) {
  Matrix3<T> out;
  inlining Matrix3<T>::__rotateZ(radians, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_scale(T sx, T sy, T sz) {
  Matrix3<T> out;
  inlining Matrix3<T>::__scale(sx, sy, sz, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_scale(T sx, T sy) {
  Matrix3<T> out;
  inlining Matrix3<T>::__scale(sx, sy, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_scale(T s) {
  Matrix3<T> out;
  inlining Matrix3<T>::__scale(s, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_scale(const Vector2<T> &s) {
  Matrix3<T> out;
  inlining Matrix3<T>::__scale(s, out);
  return out;
}

template <typename T>
Matrix3<T> Matrix3<T>::_scale(const Vector3<T> &s) {
  Matrix3<T> out;
  inlining Matrix3<T>::__scale(s, out);
  return out;
}

template <typename T>
Vector3<T> Matrix3<T>::_transformDirection(const Matrix3<T> &m, const Vector3<T> &v) {
  Vector3<T> out;
  inlining Matrix3<T>::__transformDirection(m, v, out);
  return out;
}

template <typename T>
Vector3<T> Matrix3<T>::_transformNormal(const Matrix3<T> &m, const Vector3<T> &v) {
  Vector3<T> out;
  inlining Matrix3<T>::__transformNormal(m, v, out);
  return out;
}

template <typename T>
T Matrix3<T>::_determinant(const Matrix3<T> &a) {
  T out;
  inlining Matrix3<T>::__determinant(a, out);
  return out;
}

template <typename T>
T Matrix3<T>::_trace(const Matrix3<T> &a) {
  T out;
  inlining Matrix3<T>::__trace(a, out);
  return out;
}

template <typename T>
bool Matrix3<T>::_equals(const Matrix3<T> &a, const Matrix3<T> &b) {
  bool out;
  inlining Matrix3<T>::__equals(a, b, out);
  return out;
}

template <typename T>
T *Matrix3<T>::_toArray(const Matrix3<T> &a) {
  T *arr = new T[9];
  inlining Matrix3<T>::__toArray(a, arr);
  return arr;
}

template <typename T>
Matrix3<T> Matrix3<T>::operator+(const Matrix3<T> &o) const {
  inlining return Matrix3<T>::_sum(*this, o);
}
template <typename T>
Matrix3<T> Matrix3<T>::operator-(const Matrix3<T> &o) const {
  inlining return Matrix3<T>::_sub(*this, o);
}
template <typename T>
Matrix3<T> Matrix3<T>::operator*(const Matrix3<T> &o) const {
  inlining return Matrix3<T>::_mul(*this, o);
}
template <typename T>
Matrix3<T> Matrix3<T>::operator*(T s) const { inlining return Matrix3<T>::_mul(*this, s); }
template <typename T>
Vector3<T> Matrix3<T>::operator*(const Vector3<T> &v) const {
  inlining return Matrix3<T>::_mul(*this, v);
}
template <typename T>
Vector2<T> Matrix3<T>::operator*(const Vector2<T> &v) const {
  inlining return Matrix3<T>::_mul(*this, v);
}
template <typename T>
Matrix3<T> Matrix3<T>::operator/(T s) const { inlining return Matrix3<T>::_div(*this, s); }
template <typename T>
Matrix3<T> Matrix3<T>::operator-() const { inlining return Matrix3<T>::_neg(*this); }

template <typename T>
Matrix3<T> &Matrix3<T>::operator+=(const Matrix3<T> &o) {
  inlining Matrix3<T>::__sum(*this, o, *this);
  return *this;
}

template <typename T>
Matrix3<T> &Matrix3<T>::operator-=(const Matrix3<T> &o) {
  inlining Matrix3<T>::__sub(*this, o, *this);
  return *this;
}

template <typename T>
Matrix3<T> &Matrix3<T>::operator*=(const Matrix3<T> &o) {
  inlining Matrix3<T>::__mul(*this, o, *this);
  return *this;
}

template <typename T>
Matrix3<T> &Matrix3<T>::operator*=(T s) {
  inlining Matrix3<T>::__mul(*this, s, *this);
  return *this;
}

template <typename T>
Matrix3<T> &Matrix3<T>::operator/=(T s) {
  inlining Matrix3<T>::__div(*this, s, *this);
  return *this;
}

template <typename T>
bool Matrix3<T>::operator==(const Matrix3<T> &o) const {
  inlining return Matrix3<T>::_equals(*this, o);
}

template <typename T>
bool Matrix3<T>::operator!=(const Matrix3<T> &o) const {
  inlining return !Matrix3<T>::_equals(*this, o);
}
