#pragma once

#include "Vector2.hpp"

template <typename T>
Vector2<T>::Vector2(T x_, T y_) : x(x_), y(y_) {}

template <typename T>
void Vector2<T>::__sum(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
}

template <typename T>
void Vector2<T>::__sub(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
}

template <typename T>
void Vector2<T>::__mul(const Vector2<T> &a, T s, Vector2<T> &out) {
  out.x = a.x * s;
  out.y = a.y * s;
}

template <typename T>
void Vector2<T>::__div(const Vector2<T> &a, T s, Vector2<T> &out) {
  out.x = a.x / s;
  out.y = a.y / s;
}

template <typename T>
void Vector2<T>::__neg(const Vector2<T> &a, Vector2<T> &out) {
  out.x = -a.x;
  out.y = -a.y;
}

template <typename T>
void Vector2<T>::__min(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = Math::min(a.x, b.x);
  out.y = Math::min(a.y, b.y);
}

template <typename T>
void Vector2<T>::__max(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = Math::max(a.x, b.x);
  out.y = Math::max(a.y, b.y);
}

template <typename T>
void Vector2<T>::__clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi,
                     Vector2<T> &out) {
  out.x = Math::clamp(v.x, lo.x, hi.x);
  out.y = Math::clamp(v.y, lo.y, hi.y);
}

template <typename T>
void Vector2<T>::__lerp(const Vector2<T> &a, const Vector2<T> &b, T t,
                    Vector2<T> &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
}

template <typename T>
void Vector2<T>::__normalize(const Vector2<T> &v, Vector2<T> &out) {
  T l;
  inlining Vector2<T>::__length(v, l);
  if (l == 0.0) {
    out.x = 0.0;
    out.y = 0.0;
    return;
  }
  out.x = v.x / l;
  out.y = v.y / l;
}

template <typename T>
void Vector2<T>::__perp(const Vector2<T> &v, Vector2<T> &out) {
  out.x = -v.y;
  out.y = v.x;
}

template <typename T>
void Vector2<T>::__rotate(const Vector2<T> &v, T radians, Vector2<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  out.x = v.x * c - v.y * s;
  out.y = v.x * s + v.y * c;
}

template <typename T>
void Vector2<T>::__rotateAround(const Vector2<T> &v, const Vector2<T> &center,
                            T radians, Vector2<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  T dx = v.x - center.x;
  T dy = v.y - center.y;
  out.x = dx * c - dy * s + center.x;
  out.y = dx * s + dy * c + center.y;
}

template <typename T>
void Vector2<T>::__reflect(const Vector2<T> &v, const Vector2<T> &normal, Vector2<T> &out) {
  T d;
  inlining Vector2<T>::__dot(v, normal, d);
  d *= 2.0;
  out.x = v.x - normal.x * d;
  out.y = v.y - normal.y * d;
}

template <typename T>
void Vector2<T>::__dot(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  out = a.x * b.x + a.y * b.y;
}

template <typename T>
void Vector2<T>::__cross(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  out = a.x * b.y - a.y * b.x;
}

template <typename T>
void Vector2<T>::__lengthSquared(const Vector2<T> &v, T &out) {
  out = v.x * v.x + v.y * v.y;
}

template <typename T>
void Vector2<T>::__length(const Vector2<T> &v, T &out) {
  using std::hypot;
  out = static_cast<T>(hypot(v.x, v.y));
}

template <typename T>
void Vector2<T>::__distance(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  using std::hypot;
  out = static_cast<T>(hypot(dx, dy));
}

template <typename T>
void Vector2<T>::__distanceSquared(const Vector2<T> &a, const Vector2<T> &b,
                               T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  out = dx * dx + dy * dy;
}

template <typename T>
void Vector2<T>::__angle(const Vector2<T> &v, T &out) {
  out = Math::atan2(v.y, v.x);
}

template <typename T>
void Vector2<T>::__angleBetween(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  T c, d;
  inlining Vector2<T>::__cross(a, b, c);
  inlining Vector2<T>::__dot(a, b, d);
  out = Math::atan2(c, d);
}

template <typename T>
void Vector2<T>::__equals(const Vector2<T> &a, const Vector2<T> &b, bool &out) {
  out = a.x == b.x && a.y == b.y;
}

template <typename T>
void Vector2<T>::__toArray(const Vector2<T> &v, T *out) {
  T values[] = {v.x, v.y};

  if (v._order == Math::Vector::DEFAULT_V2) {
    out[0] = values[0];
    out[1] = values[1];
    return;
  }

  const int *indices = Math::Vector::order(v._order);
  if (!indices)
    return;

  for (int i = 0; i < 2; ++i)
    out[i] = values[indices[i]];
}

template <typename T>
Vector2<T> Vector2<T>::_sum(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::__sum(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_sub(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::__sub(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_mul(const Vector2<T> &a, T s) {
  Vector2<T> out;
  inlining Vector2<T>::__mul(a, s, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_div(const Vector2<T> &a, T s) {
  Vector2<T> out;
  inlining Vector2<T>::__div(a, s, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_neg(const Vector2<T> &a) {
  Vector2<T> out;
  inlining Vector2<T>::__neg(a, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_min(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::__min(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_max(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::__max(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi) {
  Vector2<T> out;
  inlining Vector2<T>::__clamp(v, lo, hi, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_lerp(const Vector2<T> &a, const Vector2<T> &b, T t) {
  Vector2<T> out;
  inlining Vector2<T>::__lerp(a, b, t, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_normalize(const Vector2<T> &v) {
  Vector2<T> out;
  inlining Vector2<T>::__normalize(v, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_perp(const Vector2<T> &v) {
  Vector2<T> out;
  inlining Vector2<T>::__perp(v, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_rotate(const Vector2<T> &v, T radians) {
  Vector2<T> out;
  inlining Vector2<T>::__rotate(v, radians, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_rotateAround(const Vector2<T> &v, const Vector2<T> &center,
                              T radians) {
  Vector2<T> out;
  inlining Vector2<T>::__rotateAround(v, center, radians, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::_reflect(const Vector2<T> &v, const Vector2<T> &normal) {
  Vector2<T> out;
  inlining Vector2<T>::__reflect(v, normal, out);
  return out;
}

template <typename T>
T Vector2<T>::_dot(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::__dot(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::_cross(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::__cross(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::_lengthSquared(const Vector2<T> &v) {
  T out;
  inlining Vector2<T>::__lengthSquared(v, out);
  return out;
}

template <typename T>
T Vector2<T>::_length(const Vector2<T> &v) {
  T out;
  inlining Vector2<T>::__length(v, out);
  return out;
}

template <typename T>
T Vector2<T>::_distance(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::__distance(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::_distanceSquared(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::__distanceSquared(a, b, out);
  return out;
}

template <typename T>
bool Vector2<T>::_equals(const Vector2<T> &a, const Vector2<T> &b) {
  bool out;
  inlining Vector2<T>::__equals(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::_angle(const Vector2<T> &v) {
  T out;
  inlining Vector2<T>::__angle(v, out);
  return out;
}

template <typename T>
T Vector2<T>::_angleBetween(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::__angleBetween(a, b, out);
  return out;
}

template <typename T>
T *Vector2<T>::_toArray(const Vector2<T> &v) {
  T *arr = new T[2];
  inlining Vector2<T>::__toArray(v, arr);
  return arr;
}

template <typename T>
Vector2<T> Vector2<T>::_zero() { return Vector2<T>{0.0, 0.0}; }
template <typename T>
Vector2<T> Vector2<T>::_one() { return Vector2<T>{1.0, 1.0}; }
template <typename T>
Vector2<T> Vector2<T>::_unitX() { return Vector2<T>{1.0, 0.0}; }
template <typename T>
Vector2<T> Vector2<T>::_unitY() { return Vector2<T>{0.0, 1.0}; }

template <typename T>
Vector2<T> Vector2<T>::operator+(const Vector2<T> &o) const {
  inlining return Vector2<T>::_sum(*this, o);
}
template <typename T>
Vector2<T> Vector2<T>::operator-(const Vector2<T> &o) const {
  inlining return Vector2<T>::_sub(*this, o);
}
template <typename T>
Vector2<T> Vector2<T>::operator*(const Vector2<T> &o) const { return {x * o.x, y * o.y}; }
template <typename T>
Vector2<T> Vector2<T>::operator/(const Vector2<T> &o) const { return {x / o.x, y / o.y}; }
template <typename T>
Vector2<T> Vector2<T>::operator*(T s) const { return Vector2<T>::_mul(*this, s); }
template <typename T>
Vector2<T> Vector2<T>::operator/(T s) const { return Vector2<T>::_div(*this, s); }
template <typename T>
Vector2<T> Vector2<T>::operator-() const { return Vector2<T>::_neg(*this); }

template <typename T>
Vector2<T> &Vector2<T>::operator+=(const Vector2<T> &o) {
  inlining Vector2<T>::__sum(*this, o, *this);
  return *this;
}

template <typename T>
Vector2<T> &Vector2<T>::operator-=(const Vector2<T> &o) {
  inlining Vector2<T>::__sub(*this, o, *this);
  return *this;
}
template <typename T>
Vector2<T> &Vector2<T>::operator*=(const Vector2<T> &o) { x *= o.x; y *= o.y; return *this; }
template <typename T>
Vector2<T> &Vector2<T>::operator/=(const Vector2<T> &o) { x /= o.x; y /= o.y; return *this; }

template <typename T>
Vector2<T> &Vector2<T>::operator*=(T s) {
  inlining Vector2<T>::__mul(*this, s, *this);
  return *this;
}

template <typename T>
Vector2<T> &Vector2<T>::operator/=(T s) {
  inlining Vector2<T>::__div(*this, s, *this);
  return *this;
}

template <typename T>
bool Vector2<T>::operator==(const Vector2<T> &o) const {
  inlining return Vector2<T>::_equals(*this, o);
}

template <typename T>
bool Vector2<T>::operator!=(const Vector2<T> &o) const {
  inlining return !Vector2<T>::_equals(*this, o);
}
