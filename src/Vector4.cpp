#include "Vector4.hpp"

Vector4::Vector4(double x_, double y_, double z_, double w_)
    : x(x_), y(y_), z(z_), w(w_) {}

void Vector4::_sum(const Vector4 &a, const Vector4 &b, Vector4 &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
  out.w = a.w + b.w;
}

void Vector4::_sub(const Vector4 &a, const Vector4 &b, Vector4 &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
  out.w = a.w - b.w;
}

void Vector4::_mul(const Vector4 &a, double s, Vector4 &out) {
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
  out.w = a.w * s;
}

void Vector4::_div(const Vector4 &a, double s, Vector4 &out) {
  out.x = a.x / s;
  out.y = a.y / s;
  out.z = a.z / s;
  out.w = a.w / s;
}

void Vector4::_neg(const Vector4 &a, Vector4 &out) {
  out.x = -a.x;
  out.y = -a.y;
  out.z = -a.z;
  out.w = -a.w;
}

void Vector4::_min(const Vector4 &a, const Vector4 &b, Vector4 &out) {
  out.x = Math::min(a.x, b.x);
  out.y = Math::min(a.y, b.y);
  out.z = Math::min(a.z, b.z);
  out.w = Math::min(a.w, b.w);
}

void Vector4::_max(const Vector4 &a, const Vector4 &b, Vector4 &out) {
  out.x = Math::max(a.x, b.x);
  out.y = Math::max(a.y, b.y);
  out.z = Math::max(a.z, b.z);
  out.w = Math::max(a.w, b.w);
}

void Vector4::_clamp(const Vector4 &v, const Vector4 &lo, const Vector4 &hi,
                     Vector4 &out) {
  out.x = Math::clamp(v.x, lo.x, hi.x);
  out.y = Math::clamp(v.y, lo.y, hi.y);
  out.z = Math::clamp(v.z, lo.z, hi.z);
  out.w = Math::clamp(v.w, lo.w, hi.w);
}

void Vector4::_lerp(const Vector4 &a, const Vector4 &b, double t,
                    Vector4 &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
  out.z = Math::lerp(a.z, b.z, t);
  out.w = Math::lerp(a.w, b.w, t);
}

void Vector4::_normalize(const Vector4 &v, Vector4 &out) {
  double l;
  Vector4::_length(v, l);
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

void Vector4::_dot(const Vector4 &a, const Vector4 &b, double &out) {
  out = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

void Vector4::_lengthSquared(const Vector4 &v, double &out) {
  out = v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
}

void Vector4::_length(const Vector4 &v, double &out) {
  double l2;
  Vector4::_lengthSquared(v, l2);
  out = Math::sqrt(l2);
}

void Vector4::_distance(const Vector4 &a, const Vector4 &b, double &out) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  double dz = a.z - b.z;
  double dw = a.w - b.w;
  out = Math::sqrt(dx * dx + dy * dy + dz * dz + dw * dw);
}

void Vector4::_distanceSquared(const Vector4 &a, const Vector4 &b,
                               double &out) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  double dz = a.z - b.z;
  double dw = a.w - b.w;
  out = dx * dx + dy * dy + dz * dz + dw * dw;
}

void Vector4::_toArray(const Vector4 &v, double *out) {
  double values[] = {v.x, v.y, v.z, v.w};

  if (v._order == Math::Vector::DEFAULT_V4) {
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
    return;
  }

  const int *indices = Math::Vector::format(v._order);
  if (!indices)
    return;

  for (int i = 0; i < 4; ++i)
    out[i] = values[indices[i]];
}

Vector4 Vector4::sum(const Vector4 &a, const Vector4 &b) {
  Vector4 out;
  Vector4::_sum(a, b, out);
  return out;
}

Vector4 Vector4::sub(const Vector4 &a, const Vector4 &b) {
  Vector4 out;
  Vector4::_sub(a, b, out);
  return out;
}

Vector4 Vector4::mul(const Vector4 &a, double s) {
  Vector4 out;
  Vector4::_mul(a, s, out);
  return out;
}

Vector4 Vector4::div(const Vector4 &a, double s) {
  Vector4 out;
  Vector4::_div(a, s, out);
  return out;
}

Vector4 Vector4::neg(const Vector4 &a) {
  Vector4 out;
  Vector4::_neg(a, out);
  return out;
}

Vector4 Vector4::min(const Vector4 &a, const Vector4 &b) {
  Vector4 out;
  Vector4::_min(a, b, out);
  return out;
}

Vector4 Vector4::max(const Vector4 &a, const Vector4 &b) {
  Vector4 out;
  Vector4::_max(a, b, out);
  return out;
}

Vector4 Vector4::clamp(const Vector4 &v, const Vector4 &lo, const Vector4 &hi) {
  Vector4 out;
  Vector4::_clamp(v, lo, hi, out);
  return out;
}

Vector4 Vector4::lerp(const Vector4 &a, const Vector4 &b, double t) {
  Vector4 out;
  Vector4::_lerp(a, b, t, out);
  return out;
}

Vector4 Vector4::normalize(const Vector4 &v) {
  Vector4 out;
  Vector4::_normalize(v, out);
  return out;
}

double Vector4::dot(const Vector4 &a, const Vector4 &b) {
  double out;
  Vector4::_dot(a, b, out);
  return out;
}

double Vector4::lengthSquared(const Vector4 &v) {
  double out;
  Vector4::_lengthSquared(v, out);
  return out;
}

double Vector4::length(const Vector4 &v) {
  double out;
  Vector4::_length(v, out);
  return out;
}

double Vector4::distance(const Vector4 &a, const Vector4 &b) {
  double out;
  Vector4::_distance(a, b, out);
  return out;
}

double Vector4::distanceSquared(const Vector4 &a, const Vector4 &b) {
  double out;
  Vector4::_distanceSquared(a, b, out);
  return out;
}

double *Vector4::toArray(const Vector4 &v) {
  double *out = new double[4];
  Vector4::_toArray(v, out);
  return out;
}

Vector4 Vector4::zero() { return Vector4{0.0, 0.0, 0.0, 0.0}; }
Vector4 Vector4::one() { return Vector4{1.0, 1.0, 1.0, 1.0}; }
Vector4 Vector4::unitX() { return Vector4{1.0, 0.0, 0.0, 0.0}; }
Vector4 Vector4::unitY() { return Vector4{0.0, 1.0, 0.0, 0.0}; }
Vector4 Vector4::unitZ() { return Vector4{0.0, 0.0, 1.0, 0.0}; }
Vector4 Vector4::unitW() { return Vector4{0.0, 0.0, 0.0, 1.0}; }

Vector4 Vector4::sum(const Vector4 &o) const { return Vector4::sum(*this, o); }
Vector4 Vector4::sub(const Vector4 &o) const { return Vector4::sub(*this, o); }
Vector4 Vector4::mul(double s) const { return Vector4::mul(*this, s); }
Vector4 Vector4::div(double s) const { return Vector4::div(*this, s); }
Vector4 Vector4::neg() const { return Vector4::neg(*this); }
Vector4 Vector4::min(const Vector4 &o) const { return Vector4::min(*this, o); }
Vector4 Vector4::max(const Vector4 &o) const { return Vector4::max(*this, o); }
Vector4 Vector4::clamp(const Vector4 &lo, const Vector4 &hi) const {
  return Vector4::clamp(*this, lo, hi);
}
Vector4 Vector4::lerp(const Vector4 &o, double t) const {
  return Vector4::lerp(*this, o, t);
}
Vector4 Vector4::normalize() const { return Vector4::normalize(*this); }

double Vector4::dot(const Vector4 &o) const { return Vector4::dot(*this, o); }
double Vector4::lengthSquared() const { return Vector4::lengthSquared(*this); }
double Vector4::length() const { return Vector4::length(*this); }
double Vector4::distance(const Vector4 &o) const {
  return Vector4::distance(*this, o);
}
double Vector4::distanceSquared(const Vector4 &o) const {
  return Vector4::distanceSquared(*this, o);
}

double *Vector4::toArray() const { return Vector4::toArray(*this); }

Vector4 Vector4::operator+(const Vector4 &o) const {
  return Vector4::sum(*this, o);
}
Vector4 Vector4::operator-(const Vector4 &o) const {
  return Vector4::sub(*this, o);
}
Vector4 Vector4::operator*(double s) const { return Vector4::mul(*this, s); }
Vector4 Vector4::operator/(double s) const { return Vector4::div(*this, s); }
Vector4 Vector4::operator-() const { return Vector4::neg(*this); }

Vector4 &Vector4::operator+=(const Vector4 &o) {
  Vector4::_sum(*this, o, *this);
  return *this;
}

Vector4 &Vector4::operator-=(const Vector4 &o) {
  Vector4::_sub(*this, o, *this);
  return *this;
}

Vector4 &Vector4::operator*=(double s) {
  Vector4::_mul(*this, s, *this);
  return *this;
}

Vector4 &Vector4::operator/=(double s) {
  Vector4::_div(*this, s, *this);
  return *this;
}

bool Vector4::operator==(const Vector4 &o) const {
  return x == o.x && y == o.y && z == o.z && w == o.w;
}

bool Vector4::operator!=(const Vector4 &o) const { return !(*this == o); }