#pragma once

#include "Vector3.hpp"

template <typename T>
Vector3<T>::Vector3(T x_, T y_, T z_) : x(x_), y(y_), z(z_) {}

template <typename T>
void Vector3<T>::__sum(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
}

template <typename T>
void Vector3<T>::__sub(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
}

template <typename T>
void Vector3<T>::__mul(const Vector3<T> &a, T s, Vector3<T> &out) {
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
}

template <typename T>
void Vector3<T>::__div(const Vector3<T> &a, T s, Vector3<T> &out) {
  out.x = a.x / s;
  out.y = a.y / s;
  out.z = a.z / s;
}

template <typename T>
void Vector3<T>::__neg(const Vector3<T> &a, Vector3<T> &out) {
  out.x = -a.x;
  out.y = -a.y;
  out.z = -a.z;
}

template <typename T>
void Vector3<T>::__min(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out) {
  out.x = Math::min(a.x, b.x);
  out.y = Math::min(a.y, b.y);
  out.z = Math::min(a.z, b.z);
}

template <typename T>
void Vector3<T>::__max(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out) {
  out.x = Math::max(a.x, b.x);
  out.y = Math::max(a.y, b.y);
  out.z = Math::max(a.z, b.z);
}

template <typename T>
void Vector3<T>::__clamp(const Vector3<T> &v, const Vector3<T> &lo, const Vector3<T> &hi,
                     Vector3<T> &out) {
  out.x = Math::clamp(v.x, lo.x, hi.x);
  out.y = Math::clamp(v.y, lo.y, hi.y);
  out.z = Math::clamp(v.z, lo.z, hi.z);
}

template <typename T>
void Vector3<T>::__lerp(const Vector3<T> &a, const Vector3<T> &b, T t,
                    Vector3<T> &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
  out.z = Math::lerp(a.z, b.z, t);
}

template <typename T>
void Vector3<T>::__normalize(const Vector3<T> &v, Vector3<T> &out) {
  T l;
  inlining Vector3<T>::__length(v, l);
  if (l == 0.0) {
    out.x = 0.0;
    out.y = 0.0;
    out.z = 0.0;
    return;
  }
  out.x = v.x / l;
  out.y = v.y / l;
  out.z = v.z / l;
}

template <typename T>
void Vector3<T>::__cross(const Vector3<T> &a, const Vector3<T> &b, Vector3<T> &out) {
  T rx = a.y * b.z - a.z * b.y;
  T ry = a.z * b.x - a.x * b.z;
  T rz = a.x * b.y - a.y * b.x;
  out.x = rx;
  out.y = ry;
  out.z = rz;
}

template <typename T>
void Vector3<T>::__reflect(const Vector3<T> &v, const Vector3<T> &normal, Vector3<T> &out) {
  T d;
  inlining Vector3<T>::__dot(v, normal, d);
  d *= 2.0;
  out.x = v.x - normal.x * d;
  out.y = v.y - normal.y * d;
  out.z = v.z - normal.z * d;
}

template <typename T>
void Vector3<T>::__refract(const Vector3<T> &v, const Vector3<T> &normal, T eta,
                       Vector3<T> &out) {
  T nd;
  inlining Vector3<T>::__dot(normal, v, nd);
  T k = 1.0 - eta * eta * (1.0 - nd * nd);
  if (k < 0.0) {
    out.x = 0.0;
    out.y = 0.0;
    out.z = 0.0;
    return;
  }
  T s;
  s = eta * nd + Math::sqrt(k);
  out.x = eta * v.x - s * normal.x;
  out.y = eta * v.y - s * normal.y;
  out.z = eta * v.z - s * normal.z;
}

template <typename T>
void Vector3<T>::__dot(const Vector3<T> &a, const Vector3<T> &b, T &out) {
  out = a.x * b.x + a.y * b.y + a.z * b.z;
}

template <typename T>
void Vector3<T>::__lengthSquared(const Vector3<T> &v, T &out) {
  out = v.x * v.x + v.y * v.y + v.z * v.z;
}

template <typename T>
void Vector3<T>::__length(const Vector3<T> &v, T &out) {
  using std::hypot;
  out = static_cast<T>(hypot(hypot(v.x, v.y), v.z));
}

template <typename T>
void Vector3<T>::__distance(const Vector3<T> &a, const Vector3<T> &b, T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  T dz = a.z - b.z;
  using std::hypot;
  out = static_cast<T>(hypot(hypot(dx, dy), dz));
}

template <typename T>
void Vector3<T>::__distanceSquared(const Vector3<T> &a, const Vector3<T> &b,
                               T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  T dz = a.z - b.z;
  out = dx * dx + dy * dy + dz * dz;
}

template <typename T>
void Vector3<T>::__equals(const Vector3<T> &a, const Vector3<T> &b, bool &out) {
  out = a.x == b.x && a.y == b.y && a.z == b.z;
}

template <typename T>
void Vector3<T>::__toArray(const Vector3<T> &v, T *out) {
  T values[] = {v.x, v.y, v.z};

  if (v._order == Math::Vector::DEFAULT_V3) {
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    return;
  }

  const int *indices = Math::Vector::order(v._order);
  if (!indices)
    return;

  for (int i = 0; i < 3; ++i)
    out[i] = values[indices[i]];
}

template <typename T>
Vector3<T> Vector3<T>::_sum(const Vector3<T> &a, const Vector3<T> &b) {
  Vector3<T> out;
  inlining Vector3<T>::__sum(a, b, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_sub(const Vector3<T> &a, const Vector3<T> &b) {
  Vector3<T> out;
  inlining Vector3<T>::__sub(a, b, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_mul(const Vector3<T> &a, T s) {
  Vector3<T> out;
  inlining Vector3<T>::__mul(a, s, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_div(const Vector3<T> &a, T s) {
  Vector3<T> out;
  inlining Vector3<T>::__div(a, s, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_neg(const Vector3<T> &a) {
  Vector3<T> out;
  inlining Vector3<T>::__neg(a, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_min(const Vector3<T> &a, const Vector3<T> &b) {
  Vector3<T> out;
  inlining Vector3<T>::__min(a, b, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_max(const Vector3<T> &a, const Vector3<T> &b) {
  Vector3<T> out;
  inlining Vector3<T>::__max(a, b, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_clamp(const Vector3<T> &v, const Vector3<T> &lo, const Vector3<T> &hi) {
  Vector3<T> out;
  inlining Vector3<T>::__clamp(v, lo, hi, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_lerp(const Vector3<T> &a, const Vector3<T> &b, T t) {
  Vector3<T> out;
  inlining Vector3<T>::__lerp(a, b, t, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_normalize(const Vector3<T> &v) {
  Vector3<T> out;
  inlining Vector3<T>::__normalize(v, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_cross(const Vector3<T> &a, const Vector3<T> &b) {
  Vector3<T> out;
  inlining Vector3<T>::__cross(a, b, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_reflect(const Vector3<T> &v, const Vector3<T> &normal) {
  Vector3<T> out;
  inlining Vector3<T>::__reflect(v, normal, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_refract(const Vector3<T> &v, const Vector3<T> &normal, T eta) {
  Vector3<T> out;
  inlining Vector3<T>::__refract(v, normal, eta, out);
  return out;
}

template <typename T>
T Vector3<T>::_dot(const Vector3<T> &a, const Vector3<T> &b) {
  T out;
  inlining Vector3<T>::__dot(a, b, out);
  return out;
}

template <typename T>
T Vector3<T>::_lengthSquared(const Vector3<T> &v) {
  T out;
  inlining Vector3<T>::__lengthSquared(v, out);
  return out;
}

template <typename T>
T Vector3<T>::_length(const Vector3<T> &v) {
  T out;
  inlining Vector3<T>::__length(v, out);
  return out;
}

template <typename T>
T Vector3<T>::_distance(const Vector3<T> &a, const Vector3<T> &b) {
  T out;
  inlining Vector3<T>::__distance(a, b, out);
  return out;
}

template <typename T>
T Vector3<T>::_distanceSquared(const Vector3<T> &a, const Vector3<T> &b) {
  T out;
  inlining Vector3<T>::__distanceSquared(a, b, out);
  return out;
}

template <typename T>
bool Vector3<T>::_equals(const Vector3<T> &a, const Vector3<T> &b) {
  bool out;
  inlining Vector3<T>::__equals(a, b, out);
  return out;
}

template <typename T>
T *Vector3<T>::_toArray(const Vector3<T> &v) {
  T *out = new T[3];
  inlining Vector3<T>::__toArray(v, out);
  return out;
}

template <typename T>
Vector3<T> Vector3<T>::_zero() { return Vector3<T>{0.0, 0.0, 0.0}; }
template <typename T>
Vector3<T> Vector3<T>::_one() { return Vector3<T>{1.0, 1.0, 1.0}; }
template <typename T>
Vector3<T> Vector3<T>::_unitX() { return Vector3<T>{1.0, 0.0, 0.0}; }
template <typename T>
Vector3<T> Vector3<T>::_unitY() { return Vector3<T>{0.0, 1.0, 0.0}; }
template <typename T>
Vector3<T> Vector3<T>::_unitZ() { return Vector3<T>{0.0, 0.0, 1.0}; }

template <typename T>
Vector3<T> Vector3<T>::operator+(const Vector3<T> &o) const {
  inlining return Vector3<T>::_sum(*this, o);
}
template <typename T>
Vector3<T> Vector3<T>::operator-(const Vector3<T> &o) const {
  inlining return Vector3<T>::_sub(*this, o);
}
template <typename T>
Vector3<T> Vector3<T>::operator*(const Vector3<T> &o) const { return {x * o.x, y * o.y, z * o.z}; }
template <typename T>
Vector3<T> Vector3<T>::operator/(const Vector3<T> &o) const { return {x / o.x, y / o.y, z / o.z}; }
template <typename T>
Vector3<T> Vector3<T>::operator*(T s) const { return Vector3<T>::_mul(*this, s); }
template <typename T>
Vector3<T> Vector3<T>::operator/(T s) const { return Vector3<T>::_div(*this, s); }
template <typename T>
Vector3<T> Vector3<T>::operator-() const { return Vector3<T>::_neg(*this); }

template <typename T>
Vector3<T> &Vector3<T>::operator+=(const Vector3<T> &o) {
  inlining Vector3<T>::__sum(*this, o, *this);
  return *this;
}

template <typename T>
Vector3<T> &Vector3<T>::operator-=(const Vector3<T> &o) {
  inlining Vector3<T>::__sub(*this, o, *this);
  return *this;
}
template <typename T>
Vector3<T> &Vector3<T>::operator*=(const Vector3<T> &o) { x *= o.x; y *= o.y; z *= o.z; return *this; }
template <typename T>
Vector3<T> &Vector3<T>::operator/=(const Vector3<T> &o) { x /= o.x; y /= o.y; z /= o.z; return *this; }

template <typename T>
Vector3<T> &Vector3<T>::operator*=(T s) {
  inlining Vector3<T>::__mul(*this, s, *this);
  return *this;
}

template <typename T>
Vector3<T> &Vector3<T>::operator/=(T s) {
  inlining Vector3<T>::__div(*this, s, *this);
  return *this;
}

template <typename T>
bool Vector3<T>::operator==(const Vector3<T> &o) const {
  inlining return Vector3<T>::_equals(*this, o);
}

template <typename T>
bool Vector3<T>::operator!=(const Vector3<T> &o) const {
  inlining return !Vector3<T>::_equals(*this, o);
}
