#pragma once

#include "Matrix4.hpp"

template <typename T>
Matrix4<T>::Matrix4(T m00_, T m01_, T m02_, T m03_,
                 T m10_, T m11_, T m12_, T m13_,
                 T m20_, T m21_, T m22_, T m23_,
                 T m30_, T m31_, T m32_, T m33_)
    : m00(m00_), m01(m01_), m02(m02_), m03(m03_), m10(m10_), m11(m11_),
      m12(m12_), m13(m13_), m20(m20_), m21(m21_), m22(m22_), m23(m23_),
      m30(m30_), m31(m31_), m32(m32_), m33(m33_) {}

template <typename T>
void Matrix4<T>::__sum(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out) {
  out.m00 = a.m00 + b.m00;
  out.m01 = a.m01 + b.m01;
  out.m02 = a.m02 + b.m02;
  out.m03 = a.m03 + b.m03;
  out.m10 = a.m10 + b.m10;
  out.m11 = a.m11 + b.m11;
  out.m12 = a.m12 + b.m12;
  out.m13 = a.m13 + b.m13;
  out.m20 = a.m20 + b.m20;
  out.m21 = a.m21 + b.m21;
  out.m22 = a.m22 + b.m22;
  out.m23 = a.m23 + b.m23;
  out.m30 = a.m30 + b.m30;
  out.m31 = a.m31 + b.m31;
  out.m32 = a.m32 + b.m32;
  out.m33 = a.m33 + b.m33;
}

template <typename T>
void Matrix4<T>::__sub(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out) {
  out.m00 = a.m00 - b.m00;
  out.m01 = a.m01 - b.m01;
  out.m02 = a.m02 - b.m02;
  out.m03 = a.m03 - b.m03;
  out.m10 = a.m10 - b.m10;
  out.m11 = a.m11 - b.m11;
  out.m12 = a.m12 - b.m12;
  out.m13 = a.m13 - b.m13;
  out.m20 = a.m20 - b.m20;
  out.m21 = a.m21 - b.m21;
  out.m22 = a.m22 - b.m22;
  out.m23 = a.m23 - b.m23;
  out.m30 = a.m30 - b.m30;
  out.m31 = a.m31 - b.m31;
  out.m32 = a.m32 - b.m32;
  out.m33 = a.m33 - b.m33;
}

template <typename T>
void Matrix4<T>::__mul(const Matrix4<T> &a, const Matrix4<T> &b, Matrix4<T> &out) {
  T r00 = a.m00 * b.m00 + a.m01 * b.m10 + a.m02 * b.m20 + a.m03 * b.m30;
  T r01 = a.m00 * b.m01 + a.m01 * b.m11 + a.m02 * b.m21 + a.m03 * b.m31;
  T r02 = a.m00 * b.m02 + a.m01 * b.m12 + a.m02 * b.m22 + a.m03 * b.m32;
  T r03 = a.m00 * b.m03 + a.m01 * b.m13 + a.m02 * b.m23 + a.m03 * b.m33;
  T r10 = a.m10 * b.m00 + a.m11 * b.m10 + a.m12 * b.m20 + a.m13 * b.m30;
  T r11 = a.m10 * b.m01 + a.m11 * b.m11 + a.m12 * b.m21 + a.m13 * b.m31;
  T r12 = a.m10 * b.m02 + a.m11 * b.m12 + a.m12 * b.m22 + a.m13 * b.m32;
  T r13 = a.m10 * b.m03 + a.m11 * b.m13 + a.m12 * b.m23 + a.m13 * b.m33;
  T r20 = a.m20 * b.m00 + a.m21 * b.m10 + a.m22 * b.m20 + a.m23 * b.m30;
  T r21 = a.m20 * b.m01 + a.m21 * b.m11 + a.m22 * b.m21 + a.m23 * b.m31;
  T r22 = a.m20 * b.m02 + a.m21 * b.m12 + a.m22 * b.m22 + a.m23 * b.m32;
  T r23 = a.m20 * b.m03 + a.m21 * b.m13 + a.m22 * b.m23 + a.m23 * b.m33;
  T r30 = a.m30 * b.m00 + a.m31 * b.m10 + a.m32 * b.m20 + a.m33 * b.m30;
  T r31 = a.m30 * b.m01 + a.m31 * b.m11 + a.m32 * b.m21 + a.m33 * b.m31;
  T r32 = a.m30 * b.m02 + a.m31 * b.m12 + a.m32 * b.m22 + a.m33 * b.m32;
  T r33 = a.m30 * b.m03 + a.m31 * b.m13 + a.m32 * b.m23 + a.m33 * b.m33;
  out.m00 = r00;
  out.m01 = r01;
  out.m02 = r02;
  out.m03 = r03;
  out.m10 = r10;
  out.m11 = r11;
  out.m12 = r12;
  out.m13 = r13;
  out.m20 = r20;
  out.m21 = r21;
  out.m22 = r22;
  out.m23 = r23;
  out.m30 = r30;
  out.m31 = r31;
  out.m32 = r32;
  out.m33 = r33;
}

template <typename T>
void Matrix4<T>::__mul(const Matrix4<T> &a, T s, Matrix4<T> &out) {
  out.m00 = a.m00 * s;
  out.m01 = a.m01 * s;
  out.m02 = a.m02 * s;
  out.m03 = a.m03 * s;
  out.m10 = a.m10 * s;
  out.m11 = a.m11 * s;
  out.m12 = a.m12 * s;
  out.m13 = a.m13 * s;
  out.m20 = a.m20 * s;
  out.m21 = a.m21 * s;
  out.m22 = a.m22 * s;
  out.m23 = a.m23 * s;
  out.m30 = a.m30 * s;
  out.m31 = a.m31 * s;
  out.m32 = a.m32 * s;
  out.m33 = a.m33 * s;
}

template <typename T>
void Matrix4<T>::__mul(const Matrix4<T> &a, const Vector4<T> &v, Vector4<T> &out) {
  T rx = a.m00 * v.x + a.m01 * v.y + a.m02 * v.z + a.m03 * v.w;
  T ry = a.m10 * v.x + a.m11 * v.y + a.m12 * v.z + a.m13 * v.w;
  T rz = a.m20 * v.x + a.m21 * v.y + a.m22 * v.z + a.m23 * v.w;
  T rw = a.m30 * v.x + a.m31 * v.y + a.m32 * v.z + a.m33 * v.w;
  out.x = rx;
  out.y = ry;
  out.z = rz;
  out.w = rw;
}

template <typename T>
void Matrix4<T>::__div(const Matrix4<T> &a, T s, Matrix4<T> &out) {
  out.m00 = a.m00 / s;
  out.m01 = a.m01 / s;
  out.m02 = a.m02 / s;
  out.m03 = a.m03 / s;
  out.m10 = a.m10 / s;
  out.m11 = a.m11 / s;
  out.m12 = a.m12 / s;
  out.m13 = a.m13 / s;
  out.m20 = a.m20 / s;
  out.m21 = a.m21 / s;
  out.m22 = a.m22 / s;
  out.m23 = a.m23 / s;
  out.m30 = a.m30 / s;
  out.m31 = a.m31 / s;
  out.m32 = a.m32 / s;
  out.m33 = a.m33 / s;
}

template <typename T>
void Matrix4<T>::__neg(const Matrix4<T> &a, Matrix4<T> &out) {
  out.m00 = -a.m00;
  out.m01 = -a.m01;
  out.m02 = -a.m02;
  out.m03 = -a.m03;
  out.m10 = -a.m10;
  out.m11 = -a.m11;
  out.m12 = -a.m12;
  out.m13 = -a.m13;
  out.m20 = -a.m20;
  out.m21 = -a.m21;
  out.m22 = -a.m22;
  out.m23 = -a.m23;
  out.m30 = -a.m30;
  out.m31 = -a.m31;
  out.m32 = -a.m32;
  out.m33 = -a.m33;
}

template <typename T>
void Matrix4<T>::__transpose(const Matrix4<T> &a, Matrix4<T> &out) {
  out.m00 = a.m00;
  out.m01 = a.m10;
  out.m02 = a.m20;
  out.m03 = a.m30;
  out.m10 = a.m01;
  out.m11 = a.m11;
  out.m12 = a.m21;
  out.m13 = a.m31;
  out.m20 = a.m02;
  out.m21 = a.m12;
  out.m22 = a.m22;
  out.m23 = a.m32;
  out.m30 = a.m03;
  out.m31 = a.m13;
  out.m32 = a.m23;
  out.m33 = a.m33;
}

template <typename T>
void Matrix4<T>::__inverse(const Matrix4<T> &a, Matrix4<T> &out) {
  T s0 = a.m00 * a.m11 - a.m10 * a.m01;
  T s1 = a.m00 * a.m12 - a.m10 * a.m02;
  T s2 = a.m00 * a.m13 - a.m10 * a.m03;
  T s3 = a.m01 * a.m12 - a.m11 * a.m02;
  T s4 = a.m01 * a.m13 - a.m11 * a.m03;
  T s5 = a.m02 * a.m13 - a.m12 * a.m03;

  T c5 = a.m22 * a.m33 - a.m32 * a.m23;
  T c4 = a.m21 * a.m33 - a.m31 * a.m23;
  T c3 = a.m21 * a.m32 - a.m31 * a.m22;
  T c2 = a.m20 * a.m33 - a.m30 * a.m23;
  T c1 = a.m20 * a.m32 - a.m30 * a.m22;
  T c0 = a.m20 * a.m31 - a.m30 * a.m21;

  T det = s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
  if (det == 0.0) {
    inlining Matrix4<T>::__identity(out);
    return;
  }
  T inv = 1.0 / det;

  out.m00 = (a.m11 * c5 - a.m12 * c4 + a.m13 * c3) * inv;
  out.m01 = (-a.m01 * c5 + a.m02 * c4 - a.m03 * c3) * inv;
  out.m02 = (a.m31 * s5 - a.m32 * s4 + a.m33 * s3) * inv;
  out.m03 = (-a.m21 * s5 + a.m22 * s4 - a.m23 * s3) * inv;
  out.m10 = (-a.m10 * c5 + a.m12 * c2 - a.m13 * c1) * inv;
  out.m11 = (a.m00 * c5 - a.m02 * c2 + a.m03 * c1) * inv;
  out.m12 = (-a.m30 * s5 + a.m32 * s2 - a.m33 * s1) * inv;
  out.m13 = (a.m20 * s5 - a.m22 * s2 + a.m23 * s1) * inv;
  out.m20 = (a.m10 * c4 - a.m11 * c2 + a.m13 * c0) * inv;
  out.m21 = (-a.m00 * c4 + a.m01 * c2 - a.m03 * c0) * inv;
  out.m22 = (a.m30 * s4 - a.m31 * s2 + a.m33 * s0) * inv;
  out.m23 = (-a.m20 * s4 + a.m21 * s2 - a.m23 * s0) * inv;
  out.m30 = (-a.m10 * c3 + a.m11 * c1 - a.m12 * c0) * inv;
  out.m31 = (a.m00 * c3 - a.m01 * c1 + a.m02 * c0) * inv;
  out.m32 = (-a.m30 * s3 + a.m31 * s1 - a.m32 * s0) * inv;
  out.m33 = (a.m20 * s3 - a.m21 * s1 + a.m22 * s0) * inv;
}

template <typename T>
void Matrix4<T>::__identity(Matrix4<T> &out) {
  out.m00 = 1.0;
  out.m01 = 0.0;
  out.m02 = 0.0;
  out.m03 = 0.0;
  out.m10 = 0.0;
  out.m11 = 1.0;
  out.m12 = 0.0;
  out.m13 = 0.0;
  out.m20 = 0.0;
  out.m21 = 0.0;
  out.m22 = 1.0;
  out.m23 = 0.0;
  out.m30 = 0.0;
  out.m31 = 0.0;
  out.m32 = 0.0;
  out.m33 = 1.0;
}

template <typename T>
void Matrix4<T>::__zero(Matrix4<T> &out) {
  out.m00 = 0.0;
  out.m01 = 0.0;
  out.m02 = 0.0;
  out.m03 = 0.0;
  out.m10 = 0.0;
  out.m11 = 0.0;
  out.m12 = 0.0;
  out.m13 = 0.0;
  out.m20 = 0.0;
  out.m21 = 0.0;
  out.m22 = 0.0;
  out.m23 = 0.0;
  out.m30 = 0.0;
  out.m31 = 0.0;
  out.m32 = 0.0;
  out.m33 = 0.0;
}

template <typename T>
void Matrix4<T>::__translate(T tx, T ty, T tz, Matrix4<T> &out) {
  inlining Matrix4<T>::__identity(out);
  out.m03 = tx;
  out.m13 = ty;
  out.m23 = tz;
}

template <typename T>
void Matrix4<T>::__translate(const Vector3<T> &t, Matrix4<T> &out) {
  inlining Matrix4<T>::__translate(t.x, t.y, t.z, out);
}

template <typename T>
void Matrix4<T>::__scale(T sx, T sy, T sz, Matrix4<T> &out) {
  inlining Matrix4<T>::__identity(out);
  out.m00 = sx;
  out.m11 = sy;
  out.m22 = sz;
}

template <typename T>
void Matrix4<T>::__scale(T s, Matrix4<T> &out) { Matrix4<T>::__scale(s, s, s, out); }

template <typename T>
void Matrix4<T>::__scale(const Vector3<T> &s, Matrix4<T> &out) {
  inlining Matrix4<T>::__scale(s.x, s.y, s.z, out);
}

template <typename T>
void Matrix4<T>::__rotateX(T radians, Matrix4<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  inlining Matrix4<T>::__identity(out);
  out.m11 = c;
  out.m12 = -s;
  out.m21 = s;
  out.m22 = c;
}

template <typename T>
void Matrix4<T>::__rotateY(T radians, Matrix4<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  inlining Matrix4<T>::__identity(out);
  out.m00 = c;
  out.m02 = s;
  out.m20 = -s;
  out.m22 = c;
}

template <typename T>
void Matrix4<T>::__rotateZ(T radians, Matrix4<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  inlining Matrix4<T>::__identity(out);
  out.m00 = c;
  out.m01 = -s;
  out.m10 = s;
  out.m11 = c;
}

template <typename T>
void Matrix4<T>::__rotate(T radians, const Vector3<T> &axis, Matrix4<T> &out) {
  Vector3<T> a;
  inlining a = Vector3<T>::_normalize(axis);
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  T t = 1.0 - c;
  inlining Matrix4<T>::__identity(out);
  out.m00 = t * a.x * a.x + c;
  out.m01 = t * a.x * a.y - s * a.z;
  out.m02 = t * a.x * a.z + s * a.y;
  out.m10 = t * a.x * a.y + s * a.z;
  out.m11 = t * a.y * a.y + c;
  out.m12 = t * a.y * a.z - s * a.x;
  out.m20 = t * a.x * a.z - s * a.y;
  out.m21 = t * a.y * a.z + s * a.x;
  out.m22 = t * a.z * a.z + c;
}

template <typename T>
void Matrix4<T>::__perspective(T fovY, T aspect, T zNear,
                           T zFar, Matrix4<T> &out) {
  T f;
  f = 1.0 / Math::tan(fovY * 0.5);
  inlining Matrix4<T>::__zero(out);
  out.m00 = f / aspect;
  out.m11 = f;
  out.m22 = zFar / (zNear - zFar);
  out.m23 = (zFar * zNear) / (zNear - zFar);
  out.m32 = -1.0;
}

template <typename T>
void Matrix4<T>::__orthographic(T left, T right, T bottom,
                            T top, T zNear, T zFar,
                            Matrix4<T> &out) {
  inlining Matrix4<T>::__identity(out);
  out.m00 = 2.0 / (right - left);
  out.m11 = 2.0 / (top - bottom);
  out.m22 = 1.0 / (zNear - zFar);
  out.m30 = -(right + left) / (right - left);
  out.m31 = -(top + bottom) / (top - bottom);
  out.m32 = zNear / (zNear - zFar);
}

template <typename T>
void Matrix4<T>::__lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                      const Vector3<T> &up, Matrix4<T> &out) {
  Vector3<T> f;
  inlining f = Vector3<T>::_normalize(Vector3<T>::_sub(target, eye));
  Vector3<T> s;
  inlining s = Vector3<T>::_normalize(Vector3<T>::_cross(f, up));
  Vector3<T> u;
  inlining u = Vector3<T>::_cross(s, f);

  inlining Matrix4<T>::__identity(out);
  out.m00 = s.x;
  out.m10 = s.y;
  out.m20 = s.z;
  out.m01 = -u.x;
  out.m11 = -u.y;
  out.m21 = -u.z;
  out.m02 = -f.x;
  out.m12 = -f.y;
  out.m22 = -f.z;
  inlining out.m03 = -Vector3<T>::_dot(s, eye);
  inlining out.m13 = -Vector3<T>::_dot(u, eye);
  inlining out.m23 = Vector3<T>::_dot(f, eye);
}

template <typename T>
void Matrix4<T>::__transformPoint(const Matrix4<T> &m, const Vector3<T> &v,
                              Vector3<T> &out) {
  out.x = m.m00 * v.x + m.m01 * v.y + m.m02 * v.z + m.m03;
  out.y = m.m10 * v.x + m.m11 * v.y + m.m12 * v.z + m.m13;
  out.z = m.m20 * v.x + m.m21 * v.y + m.m22 * v.z + m.m23;
}

template <typename T>
void Matrix4<T>::__determinant(const Matrix4<T> &a, T &out) {
  T s0 = a.m00 * a.m11 - a.m10 * a.m01;
  T s1 = a.m00 * a.m12 - a.m10 * a.m02;
  T s2 = a.m00 * a.m13 - a.m10 * a.m03;
  T s3 = a.m01 * a.m12 - a.m11 * a.m02;
  T s4 = a.m01 * a.m13 - a.m11 * a.m03;
  T s5 = a.m02 * a.m13 - a.m12 * a.m03;
  T c5 = a.m22 * a.m33 - a.m32 * a.m23;
  T c4 = a.m21 * a.m33 - a.m31 * a.m23;
  T c3 = a.m21 * a.m32 - a.m31 * a.m22;
  T c2 = a.m20 * a.m33 - a.m30 * a.m23;
  T c1 = a.m20 * a.m32 - a.m30 * a.m22;
  T c0 = a.m20 * a.m31 - a.m30 * a.m21;
  out = s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
}

template <typename T>
void Matrix4<T>::__trace(const Matrix4<T> &a, T &out) {
  out = a.m00 + a.m11 + a.m22 + a.m33;
}

template <typename T>
void Matrix4<T>::__equals(const Matrix4<T> &a, const Matrix4<T> &b, bool &out) {
  out = a.m00 == b.m00 && a.m01 == b.m01 && a.m02 == b.m02 && a.m03 == b.m03 &&
        a.m10 == b.m10 && a.m11 == b.m11 && a.m12 == b.m12 && a.m13 == b.m13 &&
        a.m20 == b.m20 && a.m21 == b.m21 && a.m22 == b.m22 && a.m23 == b.m23 &&
        a.m30 == b.m30 && a.m31 == b.m31 && a.m32 == b.m32 && a.m33 == b.m33;
}

template <typename T>
void Matrix4<T>::__toArray(const Matrix4<T> &a, T *arr) {
  int order =
      a._order == Math::Matrix::DEFAULT ? Math::Matrix::COLUMN_MAJOR : a._order;
  if (order == Math::Matrix::ROW_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m01;
    arr[2] = a.m02;
    arr[3] = a.m03;
    arr[4] = a.m10;
    arr[5] = a.m11;
    arr[6] = a.m12;
    arr[7] = a.m13;
    arr[8] = a.m20;
    arr[9] = a.m21;
    arr[10] = a.m22;
    arr[11] = a.m23;
    arr[12] = a.m30;
    arr[13] = a.m31;
    arr[14] = a.m32;
    arr[15] = a.m33;
  } else if (order == Math::Matrix::COLUMN_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m10;
    arr[2] = a.m20;
    arr[3] = a.m30;
    arr[4] = a.m01;
    arr[5] = a.m11;
    arr[6] = a.m21;
    arr[7] = a.m31;
    arr[8] = a.m02;
    arr[9] = a.m12;
    arr[10] = a.m22;
    arr[11] = a.m32;
    arr[12] = a.m03;
    arr[13] = a.m13;
    arr[14] = a.m23;
    arr[15] = a.m33;
  }
}

template <typename T>
Matrix4<T> Matrix4<T>::_sum(const Matrix4<T> &a, const Matrix4<T> &b) {
  Matrix4<T> out;
  inlining Matrix4<T>::__sum(a, b, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_sub(const Matrix4<T> &a, const Matrix4<T> &b) {
  Matrix4<T> out;
  inlining Matrix4<T>::__sub(a, b, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_mul(const Matrix4<T> &a, const Matrix4<T> &b) {
  Matrix4<T> out;
  inlining Matrix4<T>::__mul(a, b, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_mul(const Matrix4<T> &a, T s) {
  Matrix4<T> out;
  inlining Matrix4<T>::__mul(a, s, out);
  return out;
}

template <typename T>
Vector4<T> Matrix4<T>::_mul(const Matrix4<T> &a, const Vector4<T> &v) {
  Vector4<T> out;
  inlining Matrix4<T>::__mul(a, v, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_div(const Matrix4<T> &a, T s) {
  Matrix4<T> out;
  inlining Matrix4<T>::__div(a, s, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_neg(const Matrix4<T> &a) {
  Matrix4<T> out;
  inlining Matrix4<T>::__neg(a, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_transpose(const Matrix4<T> &a) {
  Matrix4<T> out;
  inlining Matrix4<T>::__transpose(a, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_inverse(const Matrix4<T> &a) {
  Matrix4<T> out;
  inlining Matrix4<T>::__inverse(a, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_identity() {
  Matrix4<T> out;
  inlining Matrix4<T>::__identity(out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_zero() {
  Matrix4<T> out;
  inlining Matrix4<T>::__zero(out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_translate(T tx, T ty, T tz) {
  Matrix4<T> out;
  inlining Matrix4<T>::__translate(tx, ty, tz, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_translate(const Vector3<T> &t) {
  Matrix4<T> out;
  inlining Matrix4<T>::__translate(t, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_scale(T sx, T sy, T sz) {
  Matrix4<T> out;
  inlining Matrix4<T>::__scale(sx, sy, sz, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_scale(T s) {
  Matrix4<T> out;
  inlining Matrix4<T>::__scale(s, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_scale(const Vector3<T> &s) {
  Matrix4<T> out;
  inlining Matrix4<T>::__scale(s, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_rotateX(T radians) {
  Matrix4<T> out;
  inlining Matrix4<T>::__rotateX(radians, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_rotateY(T radians) {
  Matrix4<T> out;
  inlining Matrix4<T>::__rotateY(radians, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_rotateZ(T radians) {
  Matrix4<T> out;
  inlining Matrix4<T>::__rotateZ(radians, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_rotate(T radians, const Vector3<T> &axis) {
  Matrix4<T> out;
  inlining Matrix4<T>::__rotate(radians, axis, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_perspective(T fovY, T aspect, T zNear,
                             T zFar) {
  Matrix4<T> out;
  inlining Matrix4<T>::__perspective(fovY, aspect, zNear, zFar, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_orthographic(T left, T right, T bottom,
                              T top, T zNear, T zFar) {
  Matrix4<T> out;
  inlining Matrix4<T>::__orthographic(left, right, bottom, top, zNear, zFar, out);
  return out;
}

template <typename T>
Matrix4<T> Matrix4<T>::_lookAt(const Vector3<T> &eye, const Vector3<T> &target,
                        const Vector3<T> &up) {
  Matrix4<T> out;
  inlining Matrix4<T>::__lookAt(eye, target, up, out);
  return out;
}

template <typename T>
Vector3<T> Matrix4<T>::_transformPoint(const Matrix4<T> &m, const Vector3<T> &v) {
  Vector3<T> out;
  inlining Matrix4<T>::__transformPoint(m, v, out);
  return out;
}

template <typename T>
T Matrix4<T>::_determinant(const Matrix4<T> &a) {
  T out;
  inlining Matrix4<T>::__determinant(a, out);
  return out;
}

template <typename T>
T Matrix4<T>::_trace(const Matrix4<T> &a) {
  T out;
  inlining Matrix4<T>::__trace(a, out);
  return out;
}

template <typename T>
bool Matrix4<T>::_equals(const Matrix4<T> &a, const Matrix4<T> &b) {
  bool out;
  inlining Matrix4<T>::__equals(a, b, out);
  return out;
}

template <typename T>
T *Matrix4<T>::_toArray(const Matrix4<T> &a) {
  T *arr = new T[16];
  inlining Matrix4<T>::__toArray(a, arr);
  return arr;
}

template <typename T>
Matrix4<T> Matrix4<T>::operator+(const Matrix4<T> &o) const {
  inlining return Matrix4<T>::_sum(*this, o);
}
template <typename T>
Matrix4<T> Matrix4<T>::operator-(const Matrix4<T> &o) const {
  inlining return Matrix4<T>::_sub(*this, o);
}
template <typename T>
Matrix4<T> Matrix4<T>::operator*(const Matrix4<T> &o) const {
  inlining return Matrix4<T>::_mul(*this, o);
}
template <typename T>
Matrix4<T> Matrix4<T>::operator*(T s) const { inlining return Matrix4<T>::_mul(*this, s); }
template <typename T>
Vector4<T> Matrix4<T>::operator*(const Vector4<T> &v) const {
  inlining return Matrix4<T>::_mul(*this, v);
}
template <typename T>
Matrix4<T> Matrix4<T>::operator/(T s) const { inlining return Matrix4<T>::_div(*this, s); }
template <typename T>
Matrix4<T> Matrix4<T>::operator-() const { inlining return Matrix4<T>::_neg(*this); }

template <typename T>
Matrix4<T> &Matrix4<T>::operator+=(const Matrix4<T> &o) {
  inlining Matrix4<T>::__sum(*this, o, *this);
  return *this;
}

template <typename T>
Matrix4<T> &Matrix4<T>::operator-=(const Matrix4<T> &o) {
  inlining Matrix4<T>::__sub(*this, o, *this);
  return *this;
}

template <typename T>
Matrix4<T> &Matrix4<T>::operator*=(const Matrix4<T> &o) {
  inlining Matrix4<T>::__mul(*this, o, *this);
  return *this;
}

template <typename T>
Matrix4<T> &Matrix4<T>::operator*=(T s) {
  inlining Matrix4<T>::__mul(*this, s, *this);
  return *this;
}

template <typename T>
Matrix4<T> &Matrix4<T>::operator/=(T s) {
  inlining Matrix4<T>::__div(*this, s, *this);
  return *this;
}

template <typename T>
bool Matrix4<T>::operator==(const Matrix4<T> &o) const {
  inlining return Matrix4<T>::_equals(*this, o);
}

template <typename T>
bool Matrix4<T>::operator!=(const Matrix4<T> &o) const {
  inlining return !Matrix4<T>::_equals(*this, o);
}
