#include "Quaternion.hpp"

Quaternion::Quaternion(double x_, double y_, double z_, double w_)
    : x(x_), y(y_), z(z_), w(w_) {}

void Quaternion::_sum(const Quaternion &a, const Quaternion &b,
                      Quaternion &out) {
  out.x = a.x + b.x;
  out.y = a.y + b.y;
  out.z = a.z + b.z;
  out.w = a.w + b.w;
}

void Quaternion::_sub(const Quaternion &a, const Quaternion &b,
                      Quaternion &out) {
  out.x = a.x - b.x;
  out.y = a.y - b.y;
  out.z = a.z - b.z;
  out.w = a.w - b.w;
}

void Quaternion::_mul(const Quaternion &a, const Quaternion &b,
                      Quaternion &out) {
  double rx = a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y;
  double ry = a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x;
  double rz = a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w;
  double rw = a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z;
  out.x = rx;
  out.y = ry;
  out.z = rz;
  out.w = rw;
}

void Quaternion::_mul(const Quaternion &a, double s, Quaternion &out) {
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
  out.w = a.w * s;
}

void Quaternion::_div(const Quaternion &a, double s, Quaternion &out) {
  out.x = a.x / s;
  out.y = a.y / s;
  out.z = a.z / s;
  out.w = a.w / s;
}

void Quaternion::_neg(const Quaternion &a, Quaternion &out) {
  out.x = -a.x;
  out.y = -a.y;
  out.z = -a.z;
  out.w = -a.w;
}

void Quaternion::_conjugate(const Quaternion &q, Quaternion &out) {
  out.x = -q.x;
  out.y = -q.y;
  out.z = -q.z;
  out.w = q.w;
}

void Quaternion::_inverse(const Quaternion &q, Quaternion &out) {
  double l2;
  Quaternion::_lengthSquared(q, l2);
  if (l2 == 0.0) {
    Quaternion::_identity(out);
    return;
  }
  double inv = 1.0 / l2;
  out.x = -q.x * inv;
  out.y = -q.y * inv;
  out.z = -q.z * inv;
  out.w = q.w * inv;
}

void Quaternion::_normalize(const Quaternion &q, Quaternion &out) {
  double l;
  Quaternion::_length(q, l);
  if (l == 0.0) {
    Quaternion::_identity(out);
    return;
  }
  out.x = q.x / l;
  out.y = q.y / l;
  out.z = q.z / l;
  out.w = q.w / l;
}

void Quaternion::_lerp(const Quaternion &a, const Quaternion &b, double t,
                       Quaternion &out) {
  out.x = Math::lerp(a.x, b.x, t);
  out.y = Math::lerp(a.y, b.y, t);
  out.z = Math::lerp(a.z, b.z, t);
  out.w = Math::lerp(a.w, b.w, t);
  Quaternion::_normalize(out, out);
}

void Quaternion::_slerp(const Quaternion &a, const Quaternion &b, double t,
                        Quaternion &out) {
  double d;
  Quaternion::_dot(a, b, d);

  Quaternion bb = b;
  if (d < 0.0) {
    bb.x = -b.x;
    bb.y = -b.y;
    bb.z = -b.z;
    bb.w = -b.w;
    d = -d;
  }

  if (d > 0.9995) {
    Quaternion::_lerp(a, bb, t, out);
    return;
  }

  double theta0 = Math::acos(Math::clamp(d, -1.0, 1.0));
  double theta = theta0 * t;
  double sinTheta = Math::sin(theta);
  double sinTheta0 = Math::sin(theta0);
  double s0 = Math::cos(theta) - d * sinTheta / sinTheta0;
  double s1 = sinTheta / sinTheta0;

  out.x = a.x * s0 + bb.x * s1;
  out.y = a.y * s0 + bb.y * s1;
  out.z = a.z * s0 + bb.z * s1;
  out.w = a.w * s0 + bb.w * s1;
}

void Quaternion::_rotate(const Quaternion &q, const Vector3 &v, Vector3 &out) {
  double xx = q.x * q.x;
  double yy = q.y * q.y;
  double zz = q.z * q.z;
  double xy = q.x * q.y;
  double xz = q.x * q.z;
  double yz = q.y * q.z;
  double wx = q.w * q.x;
  double wy = q.w * q.y;
  double wz = q.w * q.z;

  double rx = (1.0 - 2.0 * (yy + zz)) * v.x + 2.0 * (xy - wz) * v.y +
              2.0 * (xz + wy) * v.z;
  double ry = 2.0 * (xy + wz) * v.x + (1.0 - 2.0 * (xx + zz)) * v.y +
              2.0 * (yz - wx) * v.z;
  double rz = 2.0 * (xz - wy) * v.x + 2.0 * (yz + wx) * v.y +
              (1.0 - 2.0 * (xx + yy)) * v.z;

  out.x = rx;
  out.y = ry;
  out.z = rz;
}

void Quaternion::_identity(Quaternion &out) {
  out.x = 0.0;
  out.y = 0.0;
  out.z = 0.0;
  out.w = 1.0;
}

void Quaternion::_fromAxisAngle(const Vector3 &axis, double radians,
                                Quaternion &out) {
  Vector3 a = Vector3::normalize(axis);
  double half = radians * 0.5;
  double s = Math::sin(half);
  out.x = a.x * s;
  out.y = a.y * s;
  out.z = a.z * s;
  out.w = Math::cos(half);
}

void Quaternion::_fromEuler(double pitch, double yaw, double roll,
                            Quaternion &out) {
  double cp = Math::cos(pitch * 0.5);
  double sp = Math::sin(pitch * 0.5);
  double cy = Math::cos(yaw * 0.5);
  double sy = Math::sin(yaw * 0.5);
  double cr = Math::cos(roll * 0.5);
  double sr = Math::sin(roll * 0.5);

  out.x = sp * cy * cr + cp * sy * sr;
  out.y = cp * sy * cr - sp * cy * sr;
  out.z = cp * cy * sr - sp * sy * cr;
  out.w = cp * cy * cr + sp * sy * sr;
}

void Quaternion::_fromMatrix3(const Matrix3 &m, Quaternion &out) {
  double trace = m.m00 + m.m11 + m.m22;
  if (trace > 0.0) {
    double s = Math::sqrt(trace + 1.0) * 2.0;
    out.w = 0.25 * s;
    out.x = (m.m21 - m.m12) / s;
    out.y = (m.m02 - m.m20) / s;
    out.z = (m.m10 - m.m01) / s;
  } else if (m.m00 > m.m11 && m.m00 > m.m22) {
    double s = Math::sqrt(1.0 + m.m00 - m.m11 - m.m22) * 2.0;
    out.w = (m.m21 - m.m12) / s;
    out.x = 0.25 * s;
    out.y = (m.m10 + m.m01) / s;
    out.z = (m.m20 + m.m02) / s;
  } else if (m.m11 > m.m22) {
    double s = Math::sqrt(1.0 + m.m11 - m.m00 - m.m22) * 2.0;
    out.w = (m.m02 - m.m20) / s;
    out.x = (m.m10 + m.m01) / s;
    out.y = 0.25 * s;
    out.z = (m.m21 + m.m12) / s;
  } else {
    double s = Math::sqrt(1.0 + m.m22 - m.m00 - m.m11) * 2.0;
    out.w = (m.m10 - m.m01) / s;
    out.x = (m.m20 + m.m02) / s;
    out.y = (m.m21 + m.m12) / s;
    out.z = 0.25 * s;
  }
}

void Quaternion::_fromMatrix4(const Matrix4 &m, Quaternion &out) {
  Matrix3 m3{m.m00, m.m01, m.m02, m.m10, m.m11, m.m12, m.m20, m.m21, m.m22};
  Quaternion::_fromMatrix3(m3, out);
}

void Quaternion::_toMatrix3(const Quaternion &q, Matrix3 &out) {
  double xx = q.x * q.x;
  double yy = q.y * q.y;
  double zz = q.z * q.z;
  double xy = q.x * q.y;
  double xz = q.x * q.z;
  double yz = q.y * q.z;
  double wx = q.w * q.x;
  double wy = q.w * q.y;
  double wz = q.w * q.z;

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

void Quaternion::_toMatrix4(const Quaternion &q, Matrix4 &out) {
  Matrix3 m3;
  Quaternion::_toMatrix3(q, m3);
  Matrix4::_identity(out);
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

void Quaternion::_dot(const Quaternion &a, const Quaternion &b, double &out) {
  out = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

void Quaternion::_lengthSquared(const Quaternion &q, double &out) {
  out = q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
}

void Quaternion::_length(const Quaternion &q, double &out) {
  double l2;
  Quaternion::_lengthSquared(q, l2);
  out = Math::sqrt(l2);
}

void Quaternion::_angle(const Quaternion &q, double &out) {
  out = 2.0 * Math::acos(Math::clamp(q.w, -1.0, 1.0));
}

void Quaternion::_angleBetween(const Quaternion &a, const Quaternion &b,
                               double &out) {
  double d;
  Quaternion::_dot(a, b, d);
  out = 2.0 * Math::acos(Math::clamp(Math::abs(d), -1.0, 1.0));
}

void Quaternion::_toArray(const Quaternion &q, double *out) {
  double values[] = {q.x, q.y, q.z, q.w};

  if (q._order == Math::Vector::DEFAULT_V4) {
    out[0] = values[0];
    out[1] = values[1];
    out[2] = values[2];
    out[3] = values[3];
    return;
  }

  const int *indices = Math::Vector::format(q._order);
  if (!indices)
    return;

  for (int i = 0; i < 4; ++i)
    out[i] = values[indices[i]];
}

Quaternion Quaternion::sum(const Quaternion &a, const Quaternion &b) {
  Quaternion out;
  Quaternion::_sum(a, b, out);
  return out;
}

Quaternion Quaternion::sub(const Quaternion &a, const Quaternion &b) {
  Quaternion out;
  Quaternion::_sub(a, b, out);
  return out;
}

Quaternion Quaternion::mul(const Quaternion &a, const Quaternion &b) {
  Quaternion out;
  Quaternion::_mul(a, b, out);
  return out;
}

Quaternion Quaternion::mul(const Quaternion &a, double s) {
  Quaternion out;
  Quaternion::_mul(a, s, out);
  return out;
}

Quaternion Quaternion::div(const Quaternion &a, double s) {
  Quaternion out;
  Quaternion::_div(a, s, out);
  return out;
}

Quaternion Quaternion::neg(const Quaternion &a) {
  Quaternion out;
  Quaternion::_neg(a, out);
  return out;
}

Quaternion Quaternion::conjugate(const Quaternion &q) {
  Quaternion out;
  Quaternion::_conjugate(q, out);
  return out;
}

Quaternion Quaternion::inverse(const Quaternion &q) {
  Quaternion out;
  Quaternion::_inverse(q, out);
  return out;
}

Quaternion Quaternion::normalize(const Quaternion &q) {
  Quaternion out;
  Quaternion::_normalize(q, out);
  return out;
}

Quaternion Quaternion::lerp(const Quaternion &a, const Quaternion &b,
                            double t) {
  Quaternion out;
  Quaternion::_lerp(a, b, t, out);
  return out;
}

Quaternion Quaternion::slerp(const Quaternion &a, const Quaternion &b,
                             double t) {
  Quaternion out;
  Quaternion::_slerp(a, b, t, out);
  return out;
}

Vector3 Quaternion::rotate(const Quaternion &q, const Vector3 &v) {
  Vector3 out;
  Quaternion::_rotate(q, v, out);
  return out;
}

Quaternion Quaternion::identity() {
  Quaternion out;
  Quaternion::_identity(out);
  return out;
}

Quaternion Quaternion::fromAxisAngle(const Vector3 &axis, double radians) {
  Quaternion out;
  Quaternion::_fromAxisAngle(axis, radians, out);
  return out;
}

Quaternion Quaternion::fromEuler(double pitch, double yaw, double roll) {
  Quaternion out;
  Quaternion::_fromEuler(pitch, yaw, roll, out);
  return out;
}

Quaternion Quaternion::fromMatrix3(const Matrix3 &m) {
  Quaternion out;
  Quaternion::_fromMatrix3(m, out);
  return out;
}

Quaternion Quaternion::fromMatrix4(const Matrix4 &m) {
  Quaternion out;
  Quaternion::_fromMatrix4(m, out);
  return out;
}

Matrix3 Quaternion::toMatrix3(const Quaternion &q) {
  Matrix3 out;
  Quaternion::_toMatrix3(q, out);
  return out;
}

Matrix4 Quaternion::toMatrix4(const Quaternion &q) {
  Matrix4 out;
  Quaternion::_toMatrix4(q, out);
  return out;
}

double Quaternion::dot(const Quaternion &a, const Quaternion &b) {
  double out;
  Quaternion::_dot(a, b, out);
  return out;
}

double Quaternion::lengthSquared(const Quaternion &q) {
  double out;
  Quaternion::_lengthSquared(q, out);
  return out;
}

double Quaternion::length(const Quaternion &q) {
  double out;
  Quaternion::_length(q, out);
  return out;
}

double Quaternion::angle(const Quaternion &q) {
  double out;
  Quaternion::_angle(q, out);
  return out;
}

double Quaternion::angleBetween(const Quaternion &a, const Quaternion &b) {
  double out;
  Quaternion::_angleBetween(a, b, out);
  return out;
}

double *Quaternion::toArray(const Quaternion &q) {
  double *out = new double[4];
  Quaternion::_toArray(q, out);
  return out;
}

Quaternion Quaternion::sum(const Quaternion &o) const {
  return Quaternion::sum(*this, o);
}
Quaternion Quaternion::sub(const Quaternion &o) const {
  return Quaternion::sub(*this, o);
}
Quaternion Quaternion::mul(const Quaternion &o) const {
  return Quaternion::mul(*this, o);
}
Quaternion Quaternion::mul(double s) const { return Quaternion::mul(*this, s); }
Quaternion Quaternion::div(double s) const { return Quaternion::div(*this, s); }
Quaternion Quaternion::neg() const { return Quaternion::neg(*this); }
Quaternion Quaternion::conjugate() const {
  return Quaternion::conjugate(*this);
}
Quaternion Quaternion::inverse() const { return Quaternion::inverse(*this); }
Quaternion Quaternion::normalize() const {
  return Quaternion::normalize(*this);
}
Quaternion Quaternion::lerp(const Quaternion &o, double t) const {
  return Quaternion::lerp(*this, o, t);
}
Quaternion Quaternion::slerp(const Quaternion &o, double t) const {
  return Quaternion::slerp(*this, o, t);
}
Vector3 Quaternion::rotate(const Vector3 &v) const {
  return Quaternion::rotate(*this, v);
}
Matrix3 Quaternion::toMatrix3() const { return Quaternion::toMatrix3(*this); }
Matrix4 Quaternion::toMatrix4() const { return Quaternion::toMatrix4(*this); }

double Quaternion::dot(const Quaternion &o) const {
  return Quaternion::dot(*this, o);
}
double Quaternion::lengthSquared() const {
  return Quaternion::lengthSquared(*this);
}
double Quaternion::length() const { return Quaternion::length(*this); }
double Quaternion::angle() const { return Quaternion::angle(*this); }
double Quaternion::angleTo(const Quaternion &o) const {
  return Quaternion::angleBetween(*this, o);
}

double *Quaternion::toArray() const { return Quaternion::toArray(*this); }

Quaternion Quaternion::operator+(const Quaternion &o) const {
  return Quaternion::sum(*this, o);
}
Quaternion Quaternion::operator-(const Quaternion &o) const {
  return Quaternion::sub(*this, o);
}
Quaternion Quaternion::operator*(const Quaternion &o) const {
  return Quaternion::mul(*this, o);
}
Quaternion Quaternion::operator*(double s) const {
  return Quaternion::mul(*this, s);
}
Quaternion Quaternion::operator/(double s) const {
  return Quaternion::div(*this, s);
}
Quaternion Quaternion::operator-() const { return Quaternion::neg(*this); }

Quaternion &Quaternion::operator+=(const Quaternion &o) {
  Quaternion::_sum(*this, o, *this);
  return *this;
}

Quaternion &Quaternion::operator-=(const Quaternion &o) {
  Quaternion::_sub(*this, o, *this);
  return *this;
}

Quaternion &Quaternion::operator*=(const Quaternion &o) {
  Quaternion::_mul(*this, o, *this);
  return *this;
}

Quaternion &Quaternion::operator*=(double s) {
  Quaternion::_mul(*this, s, *this);
  return *this;
}

Quaternion &Quaternion::operator/=(double s) {
  Quaternion::_div(*this, s, *this);
  return *this;
}

bool Quaternion::operator==(const Quaternion &o) const {
  return x == o.x && y == o.y && z == o.z && w == o.w;
}

bool Quaternion::operator!=(const Quaternion &o) const { return !(*this == o); }