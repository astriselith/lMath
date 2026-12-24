#pragma once

#include "Vector4.hpp"

template <typename T>
Vector4<T>::Vector4(T x_, T y_, T z_, T w_)
    : x(x_), y(y_), z(z_), w(w_) {}

template <typename T>
void Vector4<T>::__sum(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
  out.w = a.w + b.w;
}

template <typename T>
void Vector4<T>::__sub(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
  out.w = a.w - b.w;
}

template <typename T>
void Vector4<T>::__mul(const Vector4<T> &a, T s, Vector4<T> &out) {
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
  out.w = a.w * s;
}

template <typename T>
void Vector4<T>::__div(const Vector4<T> &a, T s, Vector4<T> &out) {
  out.x = a.x / s;
  out.y = a.y / s;
  out.z = a.z / s;
  out.w = a.w / s;
}

template <typename T>
void Vector4<T>::__neg(const Vector4<T> &a, Vector4<T> &out) {
  out.x = -a.x;
  out.y = -a.y;
  out.z = -a.z;
  out.w = -a.w;
}

template <typename T>
void Vector4<T>::__min(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out) {
  out.x = Math::min(a.x, b.x);
  out.y = Math::min(a.y, b.y);
  out.z = Math::min(a.z, b.z);
  out.w = Math::min(a.w, b.w);
}

template <typename T>
void Vector4<T>::__max(const Vector4<T> &a, const Vector4<T> &b, Vector4<T> &out) {
  out.x = Math::max(a.x, b.x);
  out.y = Math::max(a.y, b.y);
  out.z = Math::max(a.z, b.z);
  out.w = Math::max(a.w, b.w);
}

template <typename T>
void Vector4<T>::__clamp(const Vector4<T> &v, const Vector4<T> &lo, const Vector4<T> &hi,
                     Vector4<T> &out) {
  out.x = Math::clamp(v.x, lo.x, hi.x);
  out.y = Math::clamp(v.y, lo.y, hi.y);
  out.z = Math::clamp(v.z, lo.z, hi.z);
  out.w = Math::clamp(v.w, lo.w, hi.w);
}

template <typename T>
void Vector4<T>::__lerp(const Vector4<T> &a, const Vector4<T> &b, T t,
                    Vector4<T> &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
  out.z = Math::lerp(a.z, b.z, t);
  out.w = Math::lerp(a.w, b.w, t);
}

template <typename T>
void Vector4<T>::__normalize(const Vector4<T> &v, Vector4<T> &out) {
  T l;
  inlining Vector4<T>::__length(v, l);
  if (l == 0.0) {
    out.x = 0.0;
    out.y = 0.0;
    out.z = 0.0;
    out.w = 0.0;
    return;
  }
  out.x = v.x / l;
  out.y = v.y / l;
  out.z = v.z / l;
  out.w = v.w / l;
}

template <typename T>
void Vector4<T>::__dot(const Vector4<T> &a, const Vector4<T> &b, T &out) {
  out = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

template <typename T>
void Vector4<T>::__lengthSquared(const Vector4<T> &v, T &out) {
  out = v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
}

template <typename T>
void Vector4<T>::__length(const Vector4<T> &v, T &out) {
  using std::hypot;
  out = static_cast<T>(hypot(hypot(v.x, v.y), hypot(v.z, v.w)));
}

template <typename T>
void Vector4<T>::__distance(const Vector4<T> &a, const Vector4<T> &b, T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  T dz = a.z - b.z;
  T dw = a.w - b.w;
  using std::hypot;
  out = static_cast<T>(hypot(hypot(dx, dy), hypot(dz, dw)));
}

template <typename T>
void Vector4<T>::__distanceSquared(const Vector4<T> &a, const Vector4<T> &b,
                               T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  T dz = a.z - b.z;
  T dw = a.w - b.w;
  out = dx * dx + dy * dy + dz * dz + dw * dw;
}

template <typename T>
void Vector4<T>::__equals(const Vector4<T> &a, const Vector4<T> &b, bool &out) {
  out = a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}

template <typename T>
void Vector4<T>::__toArray(const Vector4<T> &v, T *out) {
  T values[] = {v.x, v.y, v.z, v.w};

  if (v._order == Math::Vector::DEFAULT_V4) {
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
    return;
  }

  const int *indices = Math::Vector::order(v._order);
  if (!indices)
    return;

  for (int i = 0; i < 4; ++i)
    out[i] = values[indices[i]];
}

template <typename T>
Vector4<T> Vector4<T>::_sum(const Vector4<T> &a, const Vector4<T> &b) {
  Vector4<T> out;
  inlining Vector4<T>::__sum(a, b, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_sub(const Vector4<T> &a, const Vector4<T> &b) {
  Vector4<T> out;
  inlining Vector4<T>::__sub(a, b, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_mul(const Vector4<T> &a, T s) {
  Vector4<T> out;
  inlining Vector4<T>::__mul(a, s, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_div(const Vector4<T> &a, T s) {
  Vector4<T> out;
  inlining Vector4<T>::__div(a, s, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_neg(const Vector4<T> &a) {
  Vector4<T> out;
  inlining Vector4<T>::__neg(a, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_min(const Vector4<T> &a, const Vector4<T> &b) {
  Vector4<T> out;
  inlining Vector4<T>::__min(a, b, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_max(const Vector4<T> &a, const Vector4<T> &b) {
  Vector4<T> out;
  inlining Vector4<T>::__max(a, b, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_clamp(const Vector4<T> &v, const Vector4<T> &lo, const Vector4<T> &hi) {
  Vector4<T> out;
  inlining Vector4<T>::__clamp(v, lo, hi, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_lerp(const Vector4<T> &a, const Vector4<T> &b, T t) {
  Vector4<T> out;
  inlining Vector4<T>::__lerp(a, b, t, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_normalize(const Vector4<T> &v) {
  Vector4<T> out;
  inlining Vector4<T>::__normalize(v, out);
  return out;
}

template <typename T>
T Vector4<T>::_dot(const Vector4<T> &a, const Vector4<T> &b) {
  T out;
  inlining Vector4<T>::__dot(a, b, out);
  return out;
}

template <typename T>
T Vector4<T>::_lengthSquared(const Vector4<T> &v) {
  T out;
  inlining Vector4<T>::__lengthSquared(v, out);
  return out;
}

template <typename T>
T Vector4<T>::_length(const Vector4<T> &v) {
  T out;
  inlining Vector4<T>::__length(v, out);
  return out;
}

template <typename T>
T Vector4<T>::_distance(const Vector4<T> &a, const Vector4<T> &b) {
  T out;
  inlining Vector4<T>::__distance(a, b, out);
  return out;
}

template <typename T>
T Vector4<T>::_distanceSquared(const Vector4<T> &a, const Vector4<T> &b) {
  T out;
  inlining Vector4<T>::__distanceSquared(a, b, out);
  return out;
}

template <typename T>
bool Vector4<T>::_equals(const Vector4<T> &a, const Vector4<T> &b) {
  bool out;
  inlining Vector4<T>::__equals(a, b, out);
  return out;
}

template <typename T>
T *Vector4<T>::_toArray(const Vector4<T> &v) {
  T *out = new T[4];
  inlining Vector4<T>::__toArray(v, out);
  return out;
}

template <typename T>
Vector4<T> Vector4<T>::_zero() { return Vector4<T>{0.0, 0.0, 0.0, 0.0}; }
template <typename T>
Vector4<T> Vector4<T>::_one() { return Vector4<T>{1.0, 1.0, 1.0, 1.0}; }
template <typename T>
Vector4<T> Vector4<T>::_unitX() { return Vector4<T>{1.0, 0.0, 0.0, 0.0}; }
template <typename T>
Vector4<T> Vector4<T>::_unitY() { return Vector4<T>{0.0, 1.0, 0.0, 0.0}; }
template <typename T>
Vector4<T> Vector4<T>::_unitZ() { return Vector4<T>{0.0, 0.0, 1.0, 0.0}; }
template <typename T>
Vector4<T> Vector4<T>::_unitW() { return Vector4<T>{0.0, 0.0, 0.0, 1.0}; }

template <typename T>
Vector4<T> Vector4<T>::operator+(const Vector4<T> &o) const {
  inlining return Vector4<T>::_sum(*this, o);
}
template <typename T>
Vector4<T> Vector4<T>::operator-(const Vector4<T> &o) const {
  inlining return Vector4<T>::_sub(*this, o);
}
template <typename T>
Vector4<T> Vector4<T>::operator*(const Vector4<T> &o) const { return {x * o.x, y * o.y, z * o.z, w * o.w}; }
template <typename T>
Vector4<T> Vector4<T>::operator/(const Vector4<T> &o) const { return {x / o.x, y / o.y, z / o.z, w / o.w}; }
template <typename T>
Vector4<T> Vector4<T>::operator*(T s) const { return Vector4<T>::_mul(*this, s); }
template <typename T>
Vector4<T> Vector4<T>::operator/(T s) const { return Vector4<T>::_div(*this, s); }
template <typename T>
Vector4<T> Vector4<T>::operator-() const { return Vector4<T>::_neg(*this); }

template <typename T>
Vector4<T> &Vector4<T>::operator+=(const Vector4<T> &o) {
  inlining Vector4<T>::__sum(*this, o, *this);
  return *this;
}

template <typename T>
Vector4<T> &Vector4<T>::operator-=(const Vector4<T> &o) {
  inlining Vector4<T>::__sub(*this, o, *this);
  return *this;
}
template <typename T>
Vector4<T> &Vector4<T>::operator*=(const Vector4<T> &o) { x *= o.x; y *= o.y; z *= o.z; w *= o.w; return *this; }
template <typename T>
Vector4<T> &Vector4<T>::operator/=(const Vector4<T> &o) { x /= o.x; y /= o.y; z /= o.z; w /= o.w; return *this; }

template <typename T>
Vector4<T> &Vector4<T>::operator*=(T s) {
  inlining Vector4<T>::__mul(*this, s, *this);
  return *this;
}

template <typename T>
Vector4<T> &Vector4<T>::operator/=(T s) {
  inlining Vector4<T>::__div(*this, s, *this);
  return *this;
}

template <typename T>
bool Vector4<T>::operator==(const Vector4<T> &o) const {
  inlining return Vector4<T>::_equals(*this, o);
}

template <typename T>
bool Vector4<T>::operator!=(const Vector4<T> &o) const {
  inlining return !Vector4<T>::_equals(*this, o);
}
