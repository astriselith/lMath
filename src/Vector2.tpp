#pragma once

#include "Vector2.hpp"

template <typename T>
Vector2<T>::Vector2(T x_, T y_) : x(x_), y(y_) {}

template <typename T>
void Vector2<T>::_sum(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
}

template <typename T>
void Vector2<T>::_sub(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
}

template <typename T>
void Vector2<T>::_mul(const Vector2<T> &a, T s, Vector2<T> &out) {
  out.x = a.x * s;
  out.y = a.y * s;
}

template <typename T>
void Vector2<T>::_div(const Vector2<T> &a, T s, Vector2<T> &out) {
  out.x = a.x / s;
  out.y = a.y / s;
}

template <typename T>
void Vector2<T>::_neg(const Vector2<T> &a, Vector2<T> &out) {
  out.x = -a.x;
  out.y = -a.y;
}

template <typename T>
void Vector2<T>::_min(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = Math::min(a.x, b.x);
  out.y = Math::min(a.y, b.y);
}

template <typename T>
void Vector2<T>::_max(const Vector2<T> &a, const Vector2<T> &b, Vector2<T> &out) {
  out.x = Math::max(a.x, b.x);
  out.y = Math::max(a.y, b.y);
}

template <typename T>
void Vector2<T>::_clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi,
                     Vector2<T> &out) {
  out.x = Math::clamp(v.x, lo.x, hi.x);
  out.y = Math::clamp(v.y, lo.y, hi.y);
}

template <typename T>
void Vector2<T>::_lerp(const Vector2<T> &a, const Vector2<T> &b, T t,
                    Vector2<T> &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
}

template <typename T>
void Vector2<T>::_normalize(const Vector2<T> &v, Vector2<T> &out) {
  T l;
  inlining Vector2<T>::_length(v, l);
  if (l == 0.0) {
    out.x = 0.0;
    out.y = 0.0;
    return;
  }
  out.x = v.x / l;
  out.y = v.y / l;
}

template <typename T>
void Vector2<T>::_perp(const Vector2<T> &v, Vector2<T> &out) {
  out.x = -v.y;
  out.y = v.x;
}

template <typename T>
void Vector2<T>::_rotate(const Vector2<T> &v, T radians, Vector2<T> &out) {
  T c;
  c = Math::cos(radians);
  T s;
  s = Math::sin(radians);
  out.x = v.x * c - v.y * s;
  out.y = v.x * s + v.y * c;
}

template <typename T>
void Vector2<T>::_rotateAround(const Vector2<T> &v, const Vector2<T> &center,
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
void Vector2<T>::_reflect(const Vector2<T> &v, const Vector2<T> &normal, Vector2<T> &out) {
  T d;
  inlining Vector2<T>::_dot(v, normal, d);
  d *= 2.0;
  out.x = v.x - normal.x * d;
  out.y = v.y - normal.y * d;
}

template <typename T>
void Vector2<T>::_dot(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  out = a.x * b.x + a.y * b.y;
}

template <typename T>
void Vector2<T>::_cross(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  out = a.x * b.y - a.y * b.x;
}

template <typename T>
void Vector2<T>::_lengthSquared(const Vector2<T> &v, T &out) {
  out = v.x * v.x + v.y * v.y;
}

template <typename T>
void Vector2<T>::_length(const Vector2<T> &v, T &out) {
  T l2;
  inlining Vector2<T>::_lengthSquared(v, l2);
  out = Math::sqrt(l2);
}

template <typename T>
void Vector2<T>::_distance(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  out = Math::sqrt(dx * dx + dy * dy);
}

template <typename T>
void Vector2<T>::_distanceSquared(const Vector2<T> &a, const Vector2<T> &b,
                               T &out) {
  T dx = a.x - b.x;
  T dy = a.y - b.y;
  out = dx * dx + dy * dy;
}

template <typename T>
void Vector2<T>::_angle(const Vector2<T> &v, T &out) {
  out = Math::atan2(v.y, v.x);
}

template <typename T>
void Vector2<T>::_angleBetween(const Vector2<T> &a, const Vector2<T> &b, T &out) {
  T c, d;
  inlining Vector2<T>::_cross(a, b, c);
  inlining Vector2<T>::_dot(a, b, d);
  out = Math::atan2(c, d);
}

template <typename T>
void Vector2<T>::_equals(const Vector2<T> &a, const Vector2<T> &b, bool &out) {
  out = a.x == b.x && a.y == b.y;
}

template <typename T>
void Vector2<T>::_toArray(const Vector2<T> &v, T *out) {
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
Vector2<T> Vector2<T>::sum(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::_sum(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::sub(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::_sub(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::mul(const Vector2<T> &a, T s) {
  Vector2<T> out;
  inlining Vector2<T>::_mul(a, s, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::div(const Vector2<T> &a, T s) {
  Vector2<T> out;
  inlining Vector2<T>::_div(a, s, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::neg(const Vector2<T> &a) {
  Vector2<T> out;
  inlining Vector2<T>::_neg(a, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::min(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::_min(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::max(const Vector2<T> &a, const Vector2<T> &b) {
  Vector2<T> out;
  inlining Vector2<T>::_max(a, b, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::clamp(const Vector2<T> &v, const Vector2<T> &lo, const Vector2<T> &hi) {
  Vector2<T> out;
  inlining Vector2<T>::_clamp(v, lo, hi, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::lerp(const Vector2<T> &a, const Vector2<T> &b, T t) {
  Vector2<T> out;
  inlining Vector2<T>::_lerp(a, b, t, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::normalize(const Vector2<T> &v) {
  Vector2<T> out;
  inlining Vector2<T>::_normalize(v, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::perp(const Vector2<T> &v) {
  Vector2<T> out;
  inlining Vector2<T>::_perp(v, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::rotate(const Vector2<T> &v, T radians) {
  Vector2<T> out;
  inlining Vector2<T>::_rotate(v, radians, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::rotateAround(const Vector2<T> &v, const Vector2<T> &center,
                              T radians) {
  Vector2<T> out;
  inlining Vector2<T>::_rotateAround(v, center, radians, out);
  return out;
}

template <typename T>
Vector2<T> Vector2<T>::reflect(const Vector2<T> &v, const Vector2<T> &normal) {
  Vector2<T> out;
  inlining Vector2<T>::_reflect(v, normal, out);
  return out;
}

template <typename T>
T Vector2<T>::dot(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::_dot(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::cross(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::_cross(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::lengthSquared(const Vector2<T> &v) {
  T out;
  inlining Vector2<T>::_lengthSquared(v, out);
  return out;
}

template <typename T>
T Vector2<T>::length(const Vector2<T> &v) {
  T out;
  inlining Vector2<T>::_length(v, out);
  return out;
}

template <typename T>
T Vector2<T>::distance(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::_distance(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::distanceSquared(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::_distanceSquared(a, b, out);
  return out;
}

template <typename T>
bool Vector2<T>::equals(const Vector2<T> &a, const Vector2<T> &b) {
  bool out;
  inlining Vector2<T>::_equals(a, b, out);
  return out;
}

template <typename T>
T Vector2<T>::angle(const Vector2<T> &v) {
  T out;
  inlining Vector2<T>::_angle(v, out);
  return out;
}

template <typename T>
T Vector2<T>::angleBetween(const Vector2<T> &a, const Vector2<T> &b) {
  T out;
  inlining Vector2<T>::_angleBetween(a, b, out);
  return out;
}

template <typename T>
T *Vector2<T>::toArray(const Vector2<T> &v) {
  T *arr = new T[2];
  inlining Vector2<T>::_toArray(v, arr);
  return arr;
}

template <typename T>
Vector2<T> Vector2<T>::zero() { return Vector2<T>{0.0, 0.0}; }
template <typename T>
Vector2<T> Vector2<T>::one() { return Vector2<T>{1.0, 1.0}; }
template <typename T>
Vector2<T> Vector2<T>::unitX() { return Vector2<T>{1.0, 0.0}; }
template <typename T>
Vector2<T> Vector2<T>::unitY() { return Vector2<T>{0.0, 1.0}; }

template <typename T>
Vector2<T> Vector2<T>::operator+(const Vector2<T> &o) const {
  inlining return Vector2<T>::sum(*this, o);
}
template <typename T>
Vector2<T> Vector2<T>::operator-(const Vector2<T> &o) const {
  inlining return Vector2<T>::sub(*this, o);
}
template <typename T>
Vector2<T> Vector2<T>::operator*(const Vector2<T> &o) const { return {x * o.x, y * o.y}; }
template <typename T>
Vector2<T> Vector2<T>::operator/(const Vector2<T> &o) const { return {x / o.x, y / o.y}; }
template <typename T>
Vector2<T> Vector2<T>::operator*(T s) const { return Vector2<T>::mul(*this, s); }
template <typename T>
Vector2<T> Vector2<T>::operator/(T s) const { return Vector2<T>::div(*this, s); }
template <typename T>
Vector2<T> Vector2<T>::operator-() const { return Vector2<T>::neg(*this); }

template <typename T>
Vector2<T> &Vector2<T>::operator+=(const Vector2<T> &o) {
  inlining Vector2<T>::_sum(*this, o, *this);
  return *this;
}

template <typename T>
Vector2<T> &Vector2<T>::operator-=(const Vector2<T> &o) {
  inlining Vector2<T>::_sub(*this, o, *this);
  return *this;
}
template <typename T>
Vector2<T> &Vector2<T>::operator*=(const Vector2<T> &o) { x *= o.x; y *= o.y; return *this; }
template <typename T>
Vector2<T> &Vector2<T>::operator/=(const Vector2<T> &o) { x /= o.x; y /= o.y; return *this; }

template <typename T>
Vector2<T> &Vector2<T>::operator*=(T s) {
  inlining Vector2<T>::_mul(*this, s, *this);
  return *this;
}

template <typename T>
Vector2<T> &Vector2<T>::operator/=(T s) {
  inlining Vector2<T>::_div(*this, s, *this);
  return *this;
}

template <typename T>
bool Vector2<T>::operator==(const Vector2<T> &o) const {
  inlining return Vector2<T>::equals(*this, o);
}

template <typename T>
bool Vector2<T>::operator!=(const Vector2<T> &o) const {
  inlining return !Vector2<T>::equals(*this, o);
}
