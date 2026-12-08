#include "Vector3.hpp"

Vector3::Vector3(double x_, double y_, double z_) : x(x_), y(y_), z(z_) {}

void Vector3::_sum(const Vector3 &a, const Vector3 &b, Vector3 &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
}

void Vector3::_sub(const Vector3 &a, const Vector3 &b, Vector3 &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
}

void Vector3::_mul(const Vector3 &a, double s, Vector3 &out) {
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
}

void Vector3::_div(const Vector3 &a, double s, Vector3 &out) {
  out.x = a.x / s;
  out.y = a.y / s;
  out.z = a.z / s;
}

void Vector3::_neg(const Vector3 &a, Vector3 &out) {
  out.x = -a.x;
  out.y = -a.y;
  out.z = -a.z;
}

void Vector3::_min(const Vector3 &a, const Vector3 &b, Vector3 &out) {
  out.x = Math::min(a.x, b.x);
  out.y = Math::min(a.y, b.y);
  out.z = Math::min(a.z, b.z);
}

void Vector3::_max(const Vector3 &a, const Vector3 &b, Vector3 &out) {
  out.x = Math::max(a.x, b.x);
  out.y = Math::max(a.y, b.y);
  out.z = Math::max(a.z, b.z);
}

void Vector3::_clamp(const Vector3 &v, const Vector3 &lo, const Vector3 &hi,
                     Vector3 &out) {
  out.x = Math::clamp(v.x, lo.x, hi.x);
  out.y = Math::clamp(v.y, lo.y, hi.y);
  out.z = Math::clamp(v.z, lo.z, hi.z);
}

void Vector3::_lerp(const Vector3 &a, const Vector3 &b, double t,
                    Vector3 &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
  out.z = Math::lerp(a.z, b.z, t);
}

void Vector3::_normalize(const Vector3 &v, Vector3 &out) {
  double l;
  Vector3::_length(v, l);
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

void Vector3::_cross(const Vector3 &a, const Vector3 &b, Vector3 &out) {
  double rx = a.y * b.z - a.z * b.y;
  double ry = a.z * b.x - a.x * b.z;
  double rz = a.x * b.y - a.y * b.x;
  out.x = rx;
  out.y = ry;
  out.z = rz;
}

void Vector3::_reflect(const Vector3 &v, const Vector3 &normal, Vector3 &out) {
  double d;
  Vector3::_dot(v, normal, d);
  d *= 2.0;
  out.x = v.x - normal.x * d;
  out.y = v.y - normal.y * d;
  out.z = v.z - normal.z * d;
}

void Vector3::_refract(const Vector3 &v, const Vector3 &normal, double eta,
                       Vector3 &out) {
  double nd;
  Vector3::_dot(normal, v, nd);
  double k = 1.0 - eta * eta * (1.0 - nd * nd);
  if (k < 0.0) {
    out.x = 0.0;
    out.y = 0.0;
    out.z = 0.0;
    return;
  }
  double s = eta * nd + Math::sqrt(k);
  out.x = eta * v.x - s * normal.x;
  out.y = eta * v.y - s * normal.y;
  out.z = eta * v.z - s * normal.z;
}

void Vector3::_dot(const Vector3 &a, const Vector3 &b, double &out) {
  out = a.x * b.x + a.y * b.y + a.z * b.z;
}

void Vector3::_lengthSquared(const Vector3 &v, double &out) {
  out = v.x * v.x + v.y * v.y + v.z * v.z;
}

void Vector3::_length(const Vector3 &v, double &out) {
  double l2;
  Vector3::_lengthSquared(v, l2);
  out = Math::sqrt(l2);
}

void Vector3::_distance(const Vector3 &a, const Vector3 &b, double &out) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  double dz = a.z - b.z;
  out = Math::sqrt(dx * dx + dy * dy + dz * dz);
}

void Vector3::_distanceSquared(const Vector3 &a, const Vector3 &b,
                               double &out) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  double dz = a.z - b.z;
  out = dx * dx + dy * dy + dz * dz;
}

void Vector3::_toArray(const Vector3 &v, double *out) {
  double values[] = {v.x, v.y, v.z};

  if (v._order == Math::Vector::DEFAULT_V3) {
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    return;
  }

  const int *indices = Math::Vector::format(v._order);
  if (!indices)
    return;

  for (int i = 0; i < 3; ++i)
    out[i] = values[indices[i]];
}

Vector3 Vector3::sum(const Vector3 &a, const Vector3 &b) {
  Vector3 out;
  Vector3::_sum(a, b, out);
  return out;
}

Vector3 Vector3::sub(const Vector3 &a, const Vector3 &b) {
  Vector3 out;
  Vector3::_sub(a, b, out);
  return out;
}

Vector3 Vector3::mul(const Vector3 &a, double s) {
  Vector3 out;
  Vector3::_mul(a, s, out);
  return out;
}

Vector3 Vector3::div(const Vector3 &a, double s) {
  Vector3 out;
  Vector3::_div(a, s, out);
  return out;
}

Vector3 Vector3::neg(const Vector3 &a) {
  Vector3 out;
  Vector3::_neg(a, out);
  return out;
}

Vector3 Vector3::min(const Vector3 &a, const Vector3 &b) {
  Vector3 out;
  Vector3::_min(a, b, out);
  return out;
}

Vector3 Vector3::max(const Vector3 &a, const Vector3 &b) {
  Vector3 out;
  Vector3::_max(a, b, out);
  return out;
}

Vector3 Vector3::clamp(const Vector3 &v, const Vector3 &lo, const Vector3 &hi) {
  Vector3 out;
  Vector3::_clamp(v, lo, hi, out);
  return out;
}

Vector3 Vector3::lerp(const Vector3 &a, const Vector3 &b, double t) {
  Vector3 out;
  Vector3::_lerp(a, b, t, out);
  return out;
}

Vector3 Vector3::normalize(const Vector3 &v) {
  Vector3 out;
  Vector3::_normalize(v, out);
  return out;
}

Vector3 Vector3::cross(const Vector3 &a, const Vector3 &b) {
  Vector3 out;
  Vector3::_cross(a, b, out);
  return out;
}

Vector3 Vector3::reflect(const Vector3 &v, const Vector3 &normal) {
  Vector3 out;
  Vector3::_reflect(v, normal, out);
  return out;
}

Vector3 Vector3::refract(const Vector3 &v, const Vector3 &normal, double eta) {
  Vector3 out;
  Vector3::_refract(v, normal, eta, out);
  return out;
}

double Vector3::dot(const Vector3 &a, const Vector3 &b) {
  double out;
  Vector3::_dot(a, b, out);
  return out;
}

double Vector3::lengthSquared(const Vector3 &v) {
  double out;
  Vector3::_lengthSquared(v, out);
  return out;
}

double Vector3::length(const Vector3 &v) {
  double out;
  Vector3::_length(v, out);
  return out;
}

double Vector3::distance(const Vector3 &a, const Vector3 &b) {
  double out;
  Vector3::_distance(a, b, out);
  return out;
}

double Vector3::distanceSquared(const Vector3 &a, const Vector3 &b) {
  double out;
  Vector3::_distanceSquared(a, b, out);
  return out;
}

double *Vector3::toArray(const Vector3 &v) {
  double *out = new double[3];
  Vector3::_toArray(v, out);
  return out;
}

Vector3 Vector3::zero() { return Vector3{0.0, 0.0, 0.0}; }
Vector3 Vector3::one() { return Vector3{1.0, 1.0, 1.0}; }
Vector3 Vector3::unitX() { return Vector3{1.0, 0.0, 0.0}; }
Vector3 Vector3::unitY() { return Vector3{0.0, 1.0, 0.0}; }
Vector3 Vector3::unitZ() { return Vector3{0.0, 0.0, 1.0}; }

Vector3 Vector3::sum(const Vector3 &o) const { return Vector3::sum(*this, o); }
Vector3 Vector3::sub(const Vector3 &o) const { return Vector3::sub(*this, o); }
Vector3 Vector3::mul(double s) const { return Vector3::mul(*this, s); }
Vector3 Vector3::div(double s) const { return Vector3::div(*this, s); }
Vector3 Vector3::neg() const { return Vector3::neg(*this); }
Vector3 Vector3::min(const Vector3 &o) const { return Vector3::min(*this, o); }
Vector3 Vector3::max(const Vector3 &o) const { return Vector3::max(*this, o); }
Vector3 Vector3::clamp(const Vector3 &lo, const Vector3 &hi) const {
  return Vector3::clamp(*this, lo, hi);
}
Vector3 Vector3::lerp(const Vector3 &o, double t) const {
  return Vector3::lerp(*this, o, t);
}
Vector3 Vector3::normalize() const { return Vector3::normalize(*this); }
Vector3 Vector3::cross(const Vector3 &o) const {
  return Vector3::cross(*this, o);
}
Vector3 Vector3::reflect(const Vector3 &normal) const {
  return Vector3::reflect(*this, normal);
}
Vector3 Vector3::refract(const Vector3 &normal, double eta) const {
  return Vector3::refract(*this, normal, eta);
}

double Vector3::dot(const Vector3 &o) const { return Vector3::dot(*this, o); }
double Vector3::lengthSquared() const { return Vector3::lengthSquared(*this); }
double Vector3::length() const { return Vector3::length(*this); }
double Vector3::distance(const Vector3 &o) const {
  return Vector3::distance(*this, o);
}
double Vector3::distanceSquared(const Vector3 &o) const {
  return Vector3::distanceSquared(*this, o);
}

double *Vector3::toArray() const { return Vector3::toArray(*this); }

Vector3 Vector3::operator+(const Vector3 &o) const {
  return Vector3::sum(*this, o);
}
Vector3 Vector3::operator-(const Vector3 &o) const {
  return Vector3::sub(*this, o);
}
Vector3 Vector3::operator*(double s) const { return Vector3::mul(*this, s); }
Vector3 Vector3::operator/(double s) const { return Vector3::div(*this, s); }
Vector3 Vector3::operator-() const { return Vector3::neg(*this); }

Vector3 &Vector3::operator+=(const Vector3 &o) {
  Vector3::_sum(*this, o, *this);
  return *this;
}

Vector3 &Vector3::operator-=(const Vector3 &o) {
  Vector3::_sub(*this, o, *this);
  return *this;
}

Vector3 &Vector3::operator*=(double s) {
  Vector3::_mul(*this, s, *this);
  return *this;
}

Vector3 &Vector3::operator/=(double s) {
  Vector3::_div(*this, s, *this);
  return *this;
}

bool Vector3::operator==(const Vector3 &o) const {
  return x == o.x && y == o.y && z == o.z;
}

bool Vector3::operator!=(const Vector3 &o) const { return !(*this == o); }