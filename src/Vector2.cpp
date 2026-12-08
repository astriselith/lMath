#include "Vector2.hpp"

Vector2::Vector2(double x_, double y_) : x(x_), y(y_) {}

void Vector2::_sum(const Vector2 &a, const Vector2 &b, Vector2 &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
}

void Vector2::_sub(const Vector2 &a, const Vector2 &b, Vector2 &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
}

void Vector2::_mul(const Vector2 &a, double s, Vector2 &out) {
  out.x = a.x * s;
  out.y = a.y * s;
}

void Vector2::_div(const Vector2 &a, double s, Vector2 &out) {
  out.x = a.x / s;
  out.y = a.y / s;
}

void Vector2::_neg(const Vector2 &a, Vector2 &out) {
  out.x = -a.x;
  out.y = -a.y;
}

void Vector2::_min(const Vector2 &a, const Vector2 &b, Vector2 &out) {
  out.x = Math::min(a.x, b.x);
  out.y = Math::min(a.y, b.y);
}

void Vector2::_max(const Vector2 &a, const Vector2 &b, Vector2 &out) {
  out.x = Math::max(a.x, b.x);
  out.y = Math::max(a.y, b.y);
}

void Vector2::_clamp(const Vector2 &v, const Vector2 &lo, const Vector2 &hi,
                     Vector2 &out) {
  out.x = Math::clamp(v.x, lo.x, hi.x);
  out.y = Math::clamp(v.y, lo.y, hi.y);
}

void Vector2::_lerp(const Vector2 &a, const Vector2 &b, double t,
                    Vector2 &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
}

void Vector2::_normalize(const Vector2 &v, Vector2 &out) {
  double l;
  Vector2::_length(v, l);
  if (l == 0.0) {
    out.x = 0.0;
    out.y = 0.0;
    return;
  }
  out.x = v.x / l;
  out.y = v.y / l;
}

void Vector2::_perp(const Vector2 &v, Vector2 &out) {
  out.x = -v.y;
  out.y = v.x;
}

void Vector2::_rotate(const Vector2 &v, double radians, Vector2 &out) {
  double c = Math::cos(radians);
  double s = Math::sin(radians);
  out.x = v.x * c - v.y * s;
  out.y = v.x * s + v.y * c;
}

void Vector2::_rotateAround(const Vector2 &v, const Vector2 &center,
                            double radians, Vector2 &out) {
  double c = Math::cos(radians);
  double s = Math::sin(radians);
  double dx = v.x - center.x;
  double dy = v.y - center.y;
  out.x = dx * c - dy * s + center.x;
  out.y = dx * s + dy * c + center.y;
}

void Vector2::_reflect(const Vector2 &v, const Vector2 &normal, Vector2 &out) {
  double d;
  Vector2::_dot(v, normal, d);
  d *= 2.0;
  out.x = v.x - normal.x * d;
  out.y = v.y - normal.y * d;
}

void Vector2::_dot(const Vector2 &a, const Vector2 &b, double &out) {
  out = a.x * b.x + a.y * b.y;
}

void Vector2::_cross(const Vector2 &a, const Vector2 &b, double &out) {
  out = a.x * b.y - a.y * b.x;
}

void Vector2::_lengthSquared(const Vector2 &v, double &out) {
  out = v.x * v.x + v.y * v.y;
}

void Vector2::_length(const Vector2 &v, double &out) {
  double l2;
  Vector2::_lengthSquared(v, l2);
  out = Math::sqrt(l2);
}

void Vector2::_distance(const Vector2 &a, const Vector2 &b, double &out) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  out = Math::sqrt(dx * dx + dy * dy);
}

void Vector2::_distanceSquared(const Vector2 &a, const Vector2 &b,
                               double &out) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  out = dx * dx + dy * dy;
}

void Vector2::_angle(const Vector2 &v, double &out) {
  out = Math::atan2(v.y, v.x);
}

void Vector2::_angleBetween(const Vector2 &a, const Vector2 &b, double &out) {
  double c, d;
  Vector2::_cross(a, b, c);
  Vector2::_dot(a, b, d);
  out = Math::atan2(c, d);
}

void Vector2::_toArray(const Vector2 &v, double *out) {
  double values[] = {v.x, v.y};

  if (v._order == Math::Vector::DEFAULT_V2) {
    out[0] = values[0];
    out[1] = values[1];
    return;
  }

  const int *indices = Math::Vector::format(v._order);
  if (!indices)
    return;

  for (int i = 0; i < 2; ++i)
    out[i] = values[indices[i]];
}

Vector2 Vector2::sum(const Vector2 &a, const Vector2 &b) {
  Vector2 out;
  Vector2::_sum(a, b, out);
  return out;
}

Vector2 Vector2::sub(const Vector2 &a, const Vector2 &b) {
  Vector2 out;
  Vector2::_sub(a, b, out);
  return out;
}

Vector2 Vector2::mul(const Vector2 &a, double s) {
  Vector2 out;
  Vector2::_mul(a, s, out);
  return out;
}

Vector2 Vector2::div(const Vector2 &a, double s) {
  Vector2 out;
  Vector2::_div(a, s, out);
  return out;
}

Vector2 Vector2::neg(const Vector2 &a) {
  Vector2 out;
  Vector2::_neg(a, out);
  return out;
}

Vector2 Vector2::min(const Vector2 &a, const Vector2 &b) {
  Vector2 out;
  Vector2::_min(a, b, out);
  return out;
}

Vector2 Vector2::max(const Vector2 &a, const Vector2 &b) {
  Vector2 out;
  Vector2::_max(a, b, out);
  return out;
}

Vector2 Vector2::clamp(const Vector2 &v, const Vector2 &lo, const Vector2 &hi) {
  Vector2 out;
  Vector2::_clamp(v, lo, hi, out);
  return out;
}

Vector2 Vector2::lerp(const Vector2 &a, const Vector2 &b, double t) {
  Vector2 out;
  Vector2::_lerp(a, b, t, out);
  return out;
}

Vector2 Vector2::normalize(const Vector2 &v) {
  Vector2 out;
  Vector2::_normalize(v, out);
  return out;
}

Vector2 Vector2::perp(const Vector2 &v) {
  Vector2 out;
  Vector2::_perp(v, out);
  return out;
}

Vector2 Vector2::rotate(const Vector2 &v, double radians) {
  Vector2 out;
  Vector2::_rotate(v, radians, out);
  return out;
}

Vector2 Vector2::rotateAround(const Vector2 &v, const Vector2 &center,
                              double radians) {
  Vector2 out;
  Vector2::_rotateAround(v, center, radians, out);
  return out;
}

Vector2 Vector2::reflect(const Vector2 &v, const Vector2 &normal) {
  Vector2 out;
  Vector2::_reflect(v, normal, out);
  return out;
}

double Vector2::dot(const Vector2 &a, const Vector2 &b) {
  double out;
  Vector2::_dot(a, b, out);
  return out;
}

double Vector2::cross(const Vector2 &a, const Vector2 &b) {
  double out;
  Vector2::_cross(a, b, out);
  return out;
}

double Vector2::lengthSquared(const Vector2 &v) {
  double out;
  Vector2::_lengthSquared(v, out);
  return out;
}

double Vector2::length(const Vector2 &v) {
  double out;
  Vector2::_length(v, out);
  return out;
}

double Vector2::distance(const Vector2 &a, const Vector2 &b) {
  double out;
  Vector2::_distance(a, b, out);
  return out;
}

double Vector2::distanceSquared(const Vector2 &a, const Vector2 &b) {
  double out;
  Vector2::_distanceSquared(a, b, out);
  return out;
}

double Vector2::angle(const Vector2 &v) {
  double out;
  Vector2::_angle(v, out);
  return out;
}

double Vector2::angleBetween(const Vector2 &a, const Vector2 &b) {
  double out;
  Vector2::_angleBetween(a, b, out);
  return out;
}

double *Vector2::toArray(const Vector2 &v) {
  double *arr = new double[2];
  Vector2::_toArray(v, arr);
  return arr;
}

Vector2 Vector2::zero() { return Vector2{0.0, 0.0}; }
Vector2 Vector2::one() { return Vector2{1.0, 1.0}; }
Vector2 Vector2::unitX() { return Vector2{1.0, 0.0}; }
Vector2 Vector2::unitY() { return Vector2{0.0, 1.0}; }

Vector2 Vector2::sum(const Vector2 &o) const { return Vector2::sum(*this, o); }
Vector2 Vector2::sub(const Vector2 &o) const { return Vector2::sub(*this, o); }
Vector2 Vector2::mul(double s) const { return Vector2::mul(*this, s); }
Vector2 Vector2::div(double s) const { return Vector2::div(*this, s); }
Vector2 Vector2::neg() const { return Vector2::neg(*this); }
Vector2 Vector2::min(const Vector2 &o) const { return Vector2::min(*this, o); }
Vector2 Vector2::max(const Vector2 &o) const { return Vector2::max(*this, o); }
Vector2 Vector2::clamp(const Vector2 &lo, const Vector2 &hi) const {
  return Vector2::clamp(*this, lo, hi);
}
Vector2 Vector2::lerp(const Vector2 &o, double t) const {
  return Vector2::lerp(*this, o, t);
}
Vector2 Vector2::normalize() const { return Vector2::normalize(*this); }
Vector2 Vector2::perp() const { return Vector2::perp(*this); }
Vector2 Vector2::rotate(double radians) const {
  return Vector2::rotate(*this, radians);
}
Vector2 Vector2::rotateAround(const Vector2 &center, double radians) const {
  return Vector2::rotateAround(*this, center, radians);
}
Vector2 Vector2::reflect(const Vector2 &normal) const {
  return Vector2::reflect(*this, normal);
}

double Vector2::dot(const Vector2 &o) const { return Vector2::dot(*this, o); }
double Vector2::cross(const Vector2 &o) const {
  return Vector2::cross(*this, o);
}
double Vector2::lengthSquared() const { return Vector2::lengthSquared(*this); }
double Vector2::length() const { return Vector2::length(*this); }
double Vector2::distance(const Vector2 &o) const {
  return Vector2::distance(*this, o);
}
double Vector2::distanceSquared(const Vector2 &o) const {
  return Vector2::distanceSquared(*this, o);
}
double Vector2::angle() const { return Vector2::angle(*this); }
double Vector2::angleTo(const Vector2 &o) const {
  return Vector2::angleBetween(*this, o);
}

double *Vector2::toArray() const { return Vector2::toArray(*this); }

Vector2 Vector2::operator+(const Vector2 &o) const {
  return Vector2::sum(*this, o);
}
Vector2 Vector2::operator-(const Vector2 &o) const {
  return Vector2::sub(*this, o);
}
Vector2 Vector2::operator*(double s) const { return Vector2::mul(*this, s); }
Vector2 Vector2::operator/(double s) const { return Vector2::div(*this, s); }
Vector2 Vector2::operator-() const { return Vector2::neg(*this); }

Vector2 &Vector2::operator+=(const Vector2 &o) {
  Vector2::_sum(*this, o, *this);
  return *this;
}

Vector2 &Vector2::operator-=(const Vector2 &o) {
  Vector2::_sub(*this, o, *this);
  return *this;
}

Vector2 &Vector2::operator*=(double s) {
  Vector2::_mul(*this, s, *this);
  return *this;
}

Vector2 &Vector2::operator/=(double s) {
  Vector2::_div(*this, s, *this);
  return *this;
}

bool Vector2::operator==(const Vector2 &o) const {
  return x == o.x && y == o.y;
}

bool Vector2::operator!=(const Vector2 &o) const { return !(*this == o); }