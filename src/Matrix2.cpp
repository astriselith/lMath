#include "Matrix2.hpp"
#include "Math.hpp"

Matrix2::Matrix2(double m00_, double m01_, double m10_, double m11_)
    : m00(m00_), m01(m01_), m10(m10_), m11(m11_) {}

void Matrix2::_sum(const Matrix2 &a, const Matrix2 &b, Matrix2 &out) {
  out.m00 = a.m00 + b.m00;
  out.m01 = a.m01 + b.m01;
  out.m10 = a.m10 + b.m10;
  out.m11 = a.m11 + b.m11;
}

void Matrix2::_sub(const Matrix2 &a, const Matrix2 &b, Matrix2 &out) {
  out.m00 = a.m00 - b.m00;
  out.m01 = a.m01 - b.m01;
  out.m10 = a.m10 - b.m10;
  out.m11 = a.m11 - b.m11;
}

void Matrix2::_mul(const Matrix2 &a, const Matrix2 &b, Matrix2 &out) {
  double r00 = a.m00 * b.m00 + a.m10 * b.m01;
  double r01 = a.m01 * b.m00 + a.m11 * b.m01;
  double r10 = a.m00 * b.m10 + a.m10 * b.m11;
  double r11 = a.m01 * b.m10 + a.m11 * b.m11;
  out.m00 = r00;
  out.m01 = r01;
  out.m10 = r10;
  out.m11 = r11;
}

void Matrix2::_mul(const Matrix2 &a, double s, Matrix2 &out) {
  out.m00 = a.m00 * s;
  out.m01 = a.m01 * s;
  out.m10 = a.m10 * s;
  out.m11 = a.m11 * s;
}

void Matrix2::_mul(const Matrix2 &a, const Vector2 &v, Vector2 &out) {
  double rx = a.m00 * v.x + a.m01 * v.y;
  double ry = a.m10 * v.x + a.m11 * v.y;
  out.x = rx;
  out.y = ry;
}

void Matrix2::_div(const Matrix2 &a, double s, Matrix2 &out) {
  out.m00 = a.m00 / s;
  out.m01 = a.m01 / s;
  out.m10 = a.m10 / s;
  out.m11 = a.m11 / s;
}

void Matrix2::_neg(const Matrix2 &a, Matrix2 &out) {
  out.m00 = -a.m00;
  out.m01 = -a.m01;
  out.m10 = -a.m10;
  out.m11 = -a.m11;
}

void Matrix2::_transpose(const Matrix2 &a, Matrix2 &out) {
  out.m00 = a.m00;
  out.m01 = a.m10;
  out.m10 = a.m01;
  out.m11 = a.m11;
}

void Matrix2::_inverse(const Matrix2 &a, Matrix2 &out) {
  double det;
  inlining Matrix2::_determinant(a, det);
  if (det == 0.0) {
    inlining Matrix2::_identity(out);
    return;
  }
  double inv = 1.0 / det;
  out.m00 = a.m11 * inv;
  out.m01 = -a.m01 * inv;
  out.m10 = -a.m10 * inv;
  out.m11 = a.m00 * inv;
}

void Matrix2::_identity(Matrix2 &out) {
  out.m00 = 1.0;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = 1.0;
}

void Matrix2::_zero(Matrix2 &out) {
  out.m00 = 0.0;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = 0.0;
}

void Matrix2::_rotate(double radians, Matrix2 &out) {
  double c = Math::cos(radians);
  double s = Math::sin(radians);
  out.m00 = c;
  out.m01 = -s;
  out.m10 = s;
  out.m11 = c;
}

void Matrix2::_scale(double sx, double sy, Matrix2 &out) {
  out.m00 = sx;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = sy;
}

void Matrix2::_scale(double s, Matrix2 &out) {
  out.m00 = s;
  out.m01 = 0.0;
  out.m10 = 0.0;
  out.m11 = s;
}

void Matrix2::_determinant(const Matrix2 &a, double &out) {
  out = a.m00 * a.m11 - a.m01 * a.m10;
}

void Matrix2::_trace(const Matrix2 &a, double &out) { out = a.m00 + a.m11; }

void Matrix2::_equals(const Matrix2 &a, const Matrix2 &b, bool &out) {
  out = (a.m00 == b.m00) && (a.m01 == b.m01) && (a.m10 == b.m10) &&
        (a.m11 == b.m11);
}

void Matrix2::_toArray(const Matrix2 &a, double *arr) {
  int order =
      a._order == Math::Matrix::DEFAULT ? Math::Matrix::COLUMN_MAJOR : a._order;
  if (order == Math::Matrix::ROW_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m01;
    arr[2] = a.m10;
    arr[3] = a.m11;
  } else if (order == Math::Matrix::COLUMN_MAJOR) {
    arr[0] = a.m00;
    arr[1] = a.m10;
    arr[2] = a.m01;
    arr[3] = a.m11;
  }
}

Matrix2 Matrix2::sum(const Matrix2 &a, const Matrix2 &b) {
  Matrix2 out;
  inlining Matrix2::_sum(a, b, out);
  return out;
}

Matrix2 Matrix2::sub(const Matrix2 &a, const Matrix2 &b) {
  Matrix2 out;
  inlining Matrix2::_sub(a, b, out);
  return out;
}

Matrix2 Matrix2::mul(const Matrix2 &a, const Matrix2 &b) {
  Matrix2 out;
  inlining Matrix2::_mul(a, b, out);
  return out;
}

Matrix2 Matrix2::mul(const Matrix2 &a, double s) {
  Matrix2 out;
  inlining Matrix2::_mul(a, s, out);
  return out;
}

Vector2 Matrix2::mul(const Matrix2 &a, const Vector2 &v) {
  Vector2 out;
  inlining Matrix2::_mul(a, v, out);
  return out;
}

Matrix2 Matrix2::div(const Matrix2 &a, double s) {
  Matrix2 out;
  inlining Matrix2::_div(a, s, out);
  return out;
}

Matrix2 Matrix2::neg(const Matrix2 &a) {
  Matrix2 out;
  inlining Matrix2::_neg(a, out);
  return out;
}

Matrix2 Matrix2::transpose(const Matrix2 &a) {
  Matrix2 out;
  inlining Matrix2::_transpose(a, out);
  return out;
}

Matrix2 Matrix2::inverse(const Matrix2 &a) {
  Matrix2 out;
  inlining Matrix2::_inverse(a, out);
  return out;
}

Matrix2 Matrix2::identity() {
  Matrix2 out;
  inlining Matrix2::_identity(out);
  return out;
}

Matrix2 Matrix2::zero() {
  Matrix2 out;
  inlining Matrix2::_zero(out);
  return out;
}

Matrix2 Matrix2::rotate(double radians) {
  Matrix2 out;
  inlining Matrix2::_rotate(radians, out);
  return out;
}

Matrix2 Matrix2::scale(double sx, double sy) {
  Matrix2 out;
  inlining Matrix2::_scale(sx, sy, out);
  return out;
}

Matrix2 Matrix2::scale(double s) {
  Matrix2 out;
  inlining Matrix2::_scale(s, out);
  return out;
}

double Matrix2::determinant(const Matrix2 &a) {
  double out;
  inlining Matrix2::_determinant(a, out);
  return out;
}

double Matrix2::trace(const Matrix2 &a) {
  double out;
  inlining Matrix2::_trace(a, out);
  return out;
}

bool Matrix2::equals(const Matrix2 &a, const Matrix2 &b) {
  bool out = false;
  inlining Matrix2::_equals(a, b, out);
  return out;
}

double *Matrix2::toArray(const Matrix2 &a) {
  double *arr = new double[4];
  inlining Matrix2::_toArray(a, arr);
  return arr;
}

Matrix2 Matrix2::operator+(const Matrix2 &o) const {
  inlining return Matrix2::sum(*this, o);
}
Matrix2 Matrix2::operator-(const Matrix2 &o) const {
  inlining return Matrix2::sub(*this, o);
}
Matrix2 Matrix2::operator*(const Matrix2 &o) const {
  inlining return Matrix2::mul(*this, o);
}
Matrix2 Matrix2::operator*(double s) const {
  inlining return Matrix2::mul(*this, s);
}
Vector2 Matrix2::operator*(const Vector2 &v) const {
  inlining return Matrix2::mul(*this, v);
}
Matrix2 Matrix2::operator/(double s) const {
  inlining return Matrix2::div(*this, s);
}
Matrix2 Matrix2::operator-() const { inlining return Matrix2::neg(*this); }

Matrix2 &Matrix2::operator+=(const Matrix2 &o) {
  inlining Matrix2::_sum(*this, o, *this);
  return *this;
}

Matrix2 &Matrix2::operator-=(const Matrix2 &o) {
  inlining Matrix2::_sub(*this, o, *this);
  return *this;
}

Matrix2 &Matrix2::operator*=(const Matrix2 &o) {
  inlining Matrix2::_mul(*this, o, *this);
  return *this;
}

Matrix2 &Matrix2::operator*=(double s) {
  inlining Matrix2::_mul(*this, s, *this);
  return *this;
}

Matrix2 &Matrix2::operator/=(double s) {
  inlining Matrix2::_div(*this, s, *this);
  return *this;
}

bool Matrix2::operator==(const Matrix2 &o) const {
  inlining return Matrix2::equals(*this, o);
}

bool Matrix2::operator!=(const Matrix2 &o) const {
  inlining return !Matrix2::equals(*this, o);
}