#pragma once

#include "Quaternion.hpp"

template <typename T>
Quaternion<T>::Quaternion(T x_, T y_, T z_, T w_)
    : x(x_), y(y_), z(z_), w(w_) {}

template <typename T>
void Quaternion<T>::_sum(const Quaternion<T> &a, const Quaternion<T> &b,
                         Quaternion<T> &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
  out.w = a.w + b.w;
}

template <typename T>
void Quaternion<T>::_sub(const Quaternion<T> &a, const Quaternion<T> &b,
                         Quaternion<T> &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
  out.w = a.w - b.w;
}

template <typename T>
void Quaternion<T>::_mul(const Quaternion<T> &a, const Quaternion<T> &b,
                         Quaternion<T> &out) {
  T rx = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
  T ry = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x;
  T rz = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w;
  T rw = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
  out.x = rx;
  out.y = ry;
  out.z = rz;
  out.w = rw;
}

template <typename T>
void Quaternion<T>::_mul(const Quaternion<T> &a, T s, Quaternion<T> &out) {
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
  out.w = a.w * s;
}

template <typename T>
void Quaternion<T>::_div(const Quaternion<T> &a, T s, Quaternion<T> &out) {
  out.x = a.x / s;
  out.y = a.y / s;
  out.z = a.z / s;
  out.w = a.w / s;
}

template <typename T>
void Quaternion<T>::_neg(const Quaternion<T> &a, Quaternion<T> &out) {
  out.x = -a.x;
  out.y = -a.y;
  out.z = -a.z;
  out.w = -a.w;
}

template <typename T>
void Quaternion<T>::_conjugate(const Quaternion<T> &q, Quaternion<T> &out) {
  out.x = -q.x;
  out.y = -q.y;
  out.z = -q.z;
  out.w = q.w;
}

template <typename T>
void Quaternion<T>::_inverse(const Quaternion<T> &q, Quaternion<T> &out) {
  T l2;
  inlining Quaternion<T>::_lengthSquared(q, l2);
  if (l2 == 0.0) {
    inlining Quaternion<T>::_identity(out);
    return;
  }
  T inv = 1.0 / l2;
  out.x = -q.x * inv;
  out.y = -q.y * inv;
  out.z = -q.z * inv;
  out.w = q.w * inv;
}

template <typename T>
void Quaternion<T>::_normalize(const Quaternion<T> &q, Quaternion<T> &out) {
  T l;
  inlining Quaternion<T>::_length(q, l);
  if (l == 0.0) {
    inlining Quaternion<T>::_identity(out);
    return;
  }
  out.x = q.x / l;
  out.y = q.y / l;
  out.z = q.z / l;
  out.w = q.w / l;
}

template <typename T>
void Quaternion<T>::_lerp(const Quaternion<T> &a, const Quaternion<T> &b, T t,
                          Quaternion<T> &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
  out.z = Math::lerp(a.z, b.z, t);
  out.w = Math::lerp(a.w, b.w, t);
  inlining Quaternion<T>::_normalize(out, out);
}

template <typename T>
void Quaternion<T>::_slerp(const Quaternion<T> &a, const Quaternion<T> &b, T t,
                           Quaternion<T> &out) {
  T d;
  inlining Quaternion<T>::_dot(a, b, d);

  Quaternion<T> bb = b;
  if (d < 0.0) {
    bb.x = -b.x;
    bb.y = -b.y;
    bb.z = -b.z;
    bb.w = -b.w;
    d = -d;
  }

  if (d > 0.9995) {
    inlining Quaternion<T>::_lerp(a, bb, t, out);
    return;
  }

  T theta0;
  theta0 = Math::acos(Math::clamp(d, -1.0, 1.0));
  T theta = theta0 * t;
  T sinTheta;
  sinTheta = Math::sin(theta);
  T sinTheta0;
  sinTheta0 = Math::sin(theta0);
  T s0;
  s0 = Math::cos(theta) - d * sinTheta / sinTheta0;
  T s1 = sinTheta / sinTheta0;

  out.x = a.x * s0 + bb.x * s1;
  out.y = a.y * s0 + bb.y * s1;
  out.z = a.z * s0 + bb.z * s1;
  out.w = a.w * s0 + bb.w * s1;
}

template <typename T>
void Quaternion<T>::_rotate(const Quaternion<T> &q, const Vector3<T> &v,
                            Vector3<T> &out) {
  T xx = q.x * q.x;
  T yy = q.y * q.y;
  T zz = q.z * q.z;
  T xy = q.x * q.y;
  T xz = q.x * q.z;
  T yz = q.y * q.z;
  T wx = q.w * q.x;
  T wy = q.w * q.y;
  T wz = q.w * q.z;

  T rx = (1.0 - 2.0 * (yy + zz)) * v.x + 2.0 * (xy - wz) * v.y +
         2.0 * (xz + wy) * v.z;
  T ry = 2.0 * (xy + wz) * v.x + (1.0 - 2.0 * (xx + zz)) * v.y +
         2.0 * (yz - wx) * v.z;
  T rz = 2.0 * (xz - wy) * v.x + 2.0 * (yz + wx) * v.y +
         (1.0 - 2.0 * (xx + yy)) * v.z;

  out.x = rx;
  out.y = ry;
  out.z = rz;
}

template <typename T> void Quaternion<T>::_identity(Quaternion<T> &out) {
  out.x = 0.0;
  out.y = 0.0;
  out.z = 0.0;
  out.w = 1.0;
}

template <typename T>
void Quaternion<T>::_fromAxisAngle(const Vector3<T> &axis, T radians,
                                   Quaternion<T> &out) {
  Vector3<T> a;
  inlining a = Vector3<T>::normalize(axis);
  T half = radians * 0.5;
  T s;
  s = Math::sin(half);
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
  out.w = Math::cos(half);
}

template <typename T>
void Quaternion<T>::_fromEuler(T pitch, T yaw, T roll, Quaternion<T> &out) {
  T cp;
  cp = Math::cos(pitch * 0.5);
  T sp;
  sp = Math::sin(pitch * 0.5);
  T cy;
  cy = Math::cos(yaw * 0.5);
  T sy;
  sy = Math::sin(yaw * 0.5);
  T cr;
  cr = Math::cos(roll * 0.5);
  T sr;
  sr = Math::sin(roll * 0.5);

  out.x = sp * cy * cr + cp * sy * sr;
  out.y = cp * sy * cr - sp * cy * sr;
  out.z = cp * cy * sr - sp * sy * cr;
  out.w = cp * cy * cr + sp * sy * sr;
}

template <typename T>
void Quaternion<T>::_fromMatrix3(const Matrix3<T> &m, Quaternion<T> &out) {
  T trace = m.m00 + m.m11 + m.m22;
  if (trace > 0.0) {
    T s;
    s = Math::sqrt(trace + 1.0) * 2.0;
    out.w = 0.25 * s;
    out.x = (m.m21 - m.m12) / s;
    out.y = (m.m02 - m.m20) / s;
    out.z = (m.m10 - m.m01) / s;
  } else if (m.m00 > m.m11 && m.m00 > m.m22) {
    T s;
    s = Math::sqrt(1.0 + m.m00 - m.m11 - m.m22) * 2.0;
    out.w = (m.m21 - m.m12) / s;
    out.x = 0.25 * s;
    out.y = (m.m10 + m.m01) / s;
    out.z = (m.m20 + m.m02) / s;
  } else if (m.m11 > m.m22) {
    T s;
    s = Math::sqrt(1.0 + m.m11 - m.m00 - m.m22) * 2.0;
    out.w = (m.m02 - m.m20) / s;
    out.x = (m.m10 + m.m01) / s;
    out.y = 0.25 * s;
    out.z = (m.m21 + m.m12) / s;
  } else {
    T s;
    s = Math::sqrt(1.0 + m.m22 - m.m00 - m.m11) * 2.0;
    out.w = (m.m10 - m.m01) / s;
    out.x = (m.m20 + m.m02) / s;
    out.y = (m.m21 + m.m12) / s;
    out.z = 0.25 * s;
  }
}

template <typename T>
void Quaternion<T>::_fromMatrix4(const Matrix4<T> &m, Quaternion<T> &out) {
  Matrix3<T> m3{m.m00, m.m01, m.m02, m.m10, m.m11, m.m12, m.m20, m.m21, m.m22};
  inlining Quaternion<T>::_fromMatrix3(m3, out);
}

template <typename T>
void Quaternion<T>::_toMatrix3(const Quaternion<T> &q, Matrix3<T> &out) {
  T xx = q.x * q.x;
  T yy = q.y * q.y;
  T zz = q.z * q.z;
  T xy = q.x * q.y;
  T xz = q.x * q.z;
  T yz = q.y * q.z;
  T wx = q.w * q.x;
  T wy = q.w * q.y;
  T wz = q.w * q.z;

  out.m00 = 1.0 - 2.0 * (yy + zz);
  out.m01 = 2.0 * (xy - wz);
  out.m02 = 2.0 * (xz + wy);
  out.m10 = 2.0 * (xy + wz);
  out.m11 = 1.0 - 2.0 * (xx + zz);
  out.m12 = 2.0 * (yz - wx);
  out.m20 = 2.0 * (xz - wy);
  out.m21 = 2.0 * (yz + wx);
  out.m22 = 1.0 - 2.0 * (xx + yy);
}

template <typename T>
void Quaternion<T>::_toMatrix4(const Quaternion<T> &q, Matrix4<T> &out) {
  Matrix3<T> m3;
  inlining Quaternion<T>::_toMatrix3(q, m3);
  inlining Matrix4<T>::_identity(out);
  out.m00 = m3.m00;
  out.m01 = m3.m01;
  out.m02 = m3.m02;
  out.m10 = m3.m10;
  out.m11 = m3.m11;
  out.m12 = m3.m12;
  out.m20 = m3.m20;
  out.m21 = m3.m21;
  out.m22 = m3.m22;
}

template <typename T>
void Quaternion<T>::_dot(const Quaternion<T> &a, const Quaternion<T> &b,
                         T &out) {
  out = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

template <typename T>
void Quaternion<T>::_lengthSquared(const Quaternion<T> &q, T &out) {
  out = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
}

template <typename T>
void Quaternion<T>::_length(const Quaternion<T> &q, T &out) {
  T l2;
  inlining Quaternion<T>::_lengthSquared(q, l2);
  out = Math::sqrt(l2);
}

template <typename T>
void Quaternion<T>::_angle(const Quaternion<T> &q, T &out) {
  out = 2.0 * Math::acos(Math::clamp(q.w, -1.0, 1.0));
}

template <typename T>
void Quaternion<T>::_angleTo(const Quaternion<T> &a, const Quaternion<T> &b,
                             T &out) {
  T d;
  inlining Quaternion<T>::_dot(a, b, d);
  out = 2.0 * Math::acos(Math::clamp(Math::abs(d), -1.0, 1.0));
}

template <typename T>
void Quaternion<T>::_equals(const Quaternion<T> &a, const Quaternion<T> &b,
                            bool &out) {
  out = a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}

template <typename T>
void Quaternion<T>::_toArray(const Quaternion<T> &q, T *out) {
  T values[] = {q.x, q.y, q.z, q.w};

  if (q._order == Math::Vector::DEFAULT_V4) {
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
    return;
  }

  const int *indices = Math::Vector::order(q._order);
  if (!indices)
    return;

  for (int i = 0; i < 4; ++i)
    out[i] = values[indices[i]];
}

template <typename T>
Quaternion<T> Quaternion<T>::sum(const Quaternion<T> &a,
                                 const Quaternion<T> &b) {
  Quaternion<T> out;
  inlining Quaternion<T>::_sum(a, b, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::sub(const Quaternion<T> &a,
                                 const Quaternion<T> &b) {
  Quaternion<T> out;
  inlining Quaternion<T>::_sub(a, b, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::mul(const Quaternion<T> &a,
                                 const Quaternion<T> &b) {
  Quaternion<T> out;
  inlining Quaternion<T>::_mul(a, b, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::mul(const Quaternion<T> &a, T s) {
  Quaternion<T> out;
  inlining Quaternion<T>::_mul(a, s, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::div(const Quaternion<T> &a, T s) {
  Quaternion<T> out;
  inlining Quaternion<T>::_div(a, s, out);
  return out;
}

template <typename T> Quaternion<T> Quaternion<T>::neg(const Quaternion<T> &a) {
  Quaternion<T> out;
  inlining Quaternion<T>::_neg(a, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::conjugate(const Quaternion<T> &q) {
  Quaternion<T> out;
  inlining Quaternion<T>::_conjugate(q, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::inverse(const Quaternion<T> &q) {
  Quaternion<T> out;
  inlining Quaternion<T>::_inverse(q, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::normalize(const Quaternion<T> &q) {
  Quaternion<T> out;
  inlining Quaternion<T>::_normalize(q, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::lerp(const Quaternion<T> &a,
                                  const Quaternion<T> &b, T t) {
  Quaternion<T> out;
  inlining Quaternion<T>::_lerp(a, b, t, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::slerp(const Quaternion<T> &a,
                                   const Quaternion<T> &b, T t) {
  Quaternion<T> out;
  inlining Quaternion<T>::_slerp(a, b, t, out);
  return out;
}

template <typename T>
Vector3<T> Quaternion<T>::rotate(const Quaternion<T> &q, const Vector3<T> &v) {
  Vector3<T> out;
  inlining Quaternion<T>::_rotate(q, v, out);
  return out;
}

template <typename T> Quaternion<T> Quaternion<T>::identity() {
  Quaternion<T> out;
  inlining Quaternion<T>::_identity(out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::fromAxisAngle(const Vector3<T> &axis, T radians) {
  Quaternion<T> out;
  inlining Quaternion<T>::_fromAxisAngle(axis, radians, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::fromEuler(T pitch, T yaw, T roll) {
  Quaternion<T> out;
  inlining Quaternion<T>::_fromEuler(pitch, yaw, roll, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::fromMatrix3(const Matrix3<T> &m) {
  Quaternion<T> out;
  inlining Quaternion<T>::_fromMatrix3(m, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::fromMatrix4(const Matrix4<T> &m) {
  Quaternion<T> out;
  inlining Quaternion<T>::_fromMatrix4(m, out);
  return out;
}

template <typename T>
Matrix3<T> Quaternion<T>::toMatrix3(const Quaternion<T> &q) {
  Matrix3<T> out;
  inlining Quaternion<T>::_toMatrix3(q, out);
  return out;
}

template <typename T>
Matrix4<T> Quaternion<T>::toMatrix4(const Quaternion<T> &q) {
  Matrix4<T> out;
  inlining Quaternion<T>::_toMatrix4(q, out);
  return out;
}

template <typename T>
T Quaternion<T>::dot(const Quaternion<T> &a, const Quaternion<T> &b) {
  T out;
  inlining Quaternion<T>::_dot(a, b, out);
  return out;
}

template <typename T> T Quaternion<T>::lengthSquared(const Quaternion<T> &q) {
  T out;
  inlining Quaternion<T>::_lengthSquared(q, out);
  return out;
}

template <typename T> T Quaternion<T>::length(const Quaternion<T> &q) {
  T out;
  inlining Quaternion<T>::_length(q, out);
  return out;
}

template <typename T> T Quaternion<T>::angle(const Quaternion<T> &q) {
  T out;
  inlining Quaternion<T>::_angle(q, out);
  return out;
}

template <typename T>
T Quaternion<T>::angleTo(const Quaternion<T> &a, const Quaternion<T> &b) {
  T out;
  inlining Quaternion<T>::_angleTo(a, b, out);
  return out;
}

template <typename T>
bool Quaternion<T>::equals(const Quaternion<T> &a, const Quaternion<T> &b) {
  bool out;
  inlining Quaternion<T>::_equals(a, b, out);
  return out;
}

template <typename T> T *Quaternion<T>::toArray(const Quaternion<T> &q) {
  T *out = new T[4];
  inlining Quaternion<T>::_toArray(q, out);
  return out;
}

template <typename T>
Quaternion<T> Quaternion<T>::operator+(const Quaternion<T> &o) const {
  inlining return Quaternion<T>::sum(*this, o);
}
template <typename T>
Quaternion<T> Quaternion<T>::operator-(const Quaternion<T> &o) const {
  inlining return Quaternion<T>::sub(*this, o);
}
template <typename T>
Quaternion<T> Quaternion<T>::operator*(const Quaternion<T> &o) const {
  inlining return Quaternion<T>::mul(*this, o);
}
template <typename T>
Quaternion<T> Quaternion<T>::operator/(const Quaternion<T> &o) const {
  return Quaternion<T>::mul(*this, Quaternion<T>::inverse(o));
}
template <typename T> Quaternion<T> Quaternion<T>::operator*(T s) const {
  inlining return Quaternion<T>::mul(*this, s);
}
template <typename T> Quaternion<T> Quaternion<T>::operator/(T s) const {
  inlining return Quaternion<T>::div(*this, s);
}
template <typename T> Quaternion<T> Quaternion<T>::operator-() const {
  inlining return Quaternion<T>::neg(*this);
}

template <typename T>
Quaternion<T> &Quaternion<T>::operator+=(const Quaternion<T> &o) {
  inlining Quaternion<T>::_sum(*this, o, *this);
  return *this;
}

template <typename T>
Quaternion<T> &Quaternion<T>::operator-=(const Quaternion<T> &o) {
  inlining Quaternion<T>::_sub(*this, o, *this);
  return *this;
}

template <typename T>
Quaternion<T> &Quaternion<T>::operator*=(const Quaternion<T> &o) {
  inlining Quaternion<T>::_mul(*this, o, *this);
  return *this;
}
template <typename T>
Quaternion<T> &Quaternion<T>::operator/=(const Quaternion<T> &o) {
  *this = *this / o;
  return *this;
}

template <typename T> Quaternion<T> &Quaternion<T>::operator*=(T s) {
  inlining Quaternion<T>::_mul(*this, s, *this);
  return *this;
}

template <typename T> Quaternion<T> &Quaternion<T>::operator/=(T s) {
  inlining Quaternion<T>::_div(*this, s, *this);
  return *this;
}

template <typename T>
bool Quaternion<T>::operator==(const Quaternion<T> &o) const {
  inlining return Quaternion<T>::equals(*this, o);
}

template <typename T>
bool Quaternion<T>::operator!=(const Quaternion<T> &o) const {
  inlining return !Quaternion<T>::equals(*this, o);
}
