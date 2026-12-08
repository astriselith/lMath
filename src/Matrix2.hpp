#pragma once

#include "Math.hpp"
#include "Vector2.hpp"

class Matrix2 final {

private:
  int _order = Math::Matrix::DEFAULT;

public:
  double m00 = 1.0, m01 = 0.0;
  double m10 = 0.0, m11 = 1.0;

  Matrix2() = default;
  Matrix2(double m00_, double m01_, double m10_, double m11_);

  static void _sum(const Matrix2 &a, const Matrix2 &b, Matrix2 &out);
  static void _sub(const Matrix2 &a, const Matrix2 &b, Matrix2 &out);
  static void _mul(const Matrix2 &a, const Matrix2 &b, Matrix2 &out);
  static void _mul(const Matrix2 &a, double s, Matrix2 &out);
  static void _mul(const Matrix2 &a, const Vector2 &v, Vector2 &out);
  static void _div(const Matrix2 &a, double s, Matrix2 &out);
  static void _neg(const Matrix2 &a, Matrix2 &out);
  static void _transpose(const Matrix2 &a, Matrix2 &out);
  static void _inverse(const Matrix2 &a, Matrix2 &out);
  static void _identity(Matrix2 &out);
  static void _zero(Matrix2 &out);
  static void _rotate(double radians, Matrix2 &out);
  static void _scale(double sx, double sy, Matrix2 &out);
  static void _scale(double s, Matrix2 &out);

  static void _determinant(const Matrix2 &a, double &out);
  static void _trace(const Matrix2 &a, double &out);

  static void _equals(const Matrix2 &a, const Matrix2 &b, bool &out);
  static void _toArray(const Matrix2 &a, double *arr);

  static Matrix2 sum(const Matrix2 &a, const Matrix2 &b);
  static Matrix2 sub(const Matrix2 &a, const Matrix2 &b);
  static Matrix2 mul(const Matrix2 &a, const Matrix2 &b);
  static Matrix2 mul(const Matrix2 &a, double s);
  static Vector2 mul(const Matrix2 &a, const Vector2 &v);
  static Matrix2 div(const Matrix2 &a, double s);
  static Matrix2 neg(const Matrix2 &a);
  static Matrix2 transpose(const Matrix2 &a);
  static Matrix2 inverse(const Matrix2 &a);
  static Matrix2 identity();
  static Matrix2 zero();
  static Matrix2 rotate(double radians);
  static Matrix2 scale(double sx, double sy);
  static Matrix2 scale(double s);

  static double determinant(const Matrix2 &a);
  static double trace(const Matrix2 &a);

  static bool equals(const Matrix2 &a, const Matrix2 &b);
  static double *toArray(const Matrix2 &a);

  Matrix2 sum(const Matrix2 &o) const { return Matrix2::sum(*this, o); }
  Matrix2 sub(const Matrix2 &o) const { return Matrix2::sub(*this, o); }
  Matrix2 mul(const Matrix2 &o) const { return Matrix2::mul(*this, o); }
  Matrix2 mul(double s) const { return Matrix2::mul(*this, s); }
  Vector2 mul(const Vector2 &v) const { return Matrix2::mul(*this, v); }
  Matrix2 div(double s) const { return Matrix2::div(*this, s); }
  Matrix2 neg() const { return Matrix2::neg(*this); }
  Matrix2 transpose() const { return Matrix2::transpose(*this); }
  Matrix2 inverse() const { return Matrix2::inverse(*this); }

  double determinant() const { return Matrix2::determinant(*this); }
  double trace() const { return Matrix2::trace(*this); }

  bool equals(const Matrix2 &a) { return Matrix2::equals(*this, a); }
  double *toArray() const { return Matrix2::toArray(*this); }

  Matrix2 operator+(const Matrix2 &o) const;
  Matrix2 operator-(const Matrix2 &o) const;
  Matrix2 operator*(const Matrix2 &o) const;
  Matrix2 operator*(double s) const;
  Vector2 operator*(const Vector2 &v) const;
  Matrix2 operator/(double s) const;
  Matrix2 operator-() const;

  Matrix2 &operator+=(const Matrix2 &o);
  Matrix2 &operator-=(const Matrix2 &o);
  Matrix2 &operator*=(const Matrix2 &o);
  Matrix2 &operator*=(double s);
  Matrix2 &operator/=(double s);

  bool operator==(const Matrix2 &o) const;
  bool operator!=(const Matrix2 &o) const;
};