#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"

class Matrix3 {
private:
  int _order = Math::Matrix::DEFAULT;

public:
  double m00 = 1.0, m01 = 0.0, m02 = 0.0;
  double m10 = 0.0, m11 = 1.0, m12 = 0.0;
  double m20 = 0.0, m21 = 0.0, m22 = 1.0;

  Matrix3() = default;
  Matrix3(double m00_, double m01_, double m02_, double m10_, double m11_,
          double m12_, double m20_, double m21_, double m22_);

  static void _sum(const Matrix3 &a, const Matrix3 &b, Matrix3 &out);
  static void _sub(const Matrix3 &a, const Matrix3 &b, Matrix3 &out);
  static void _mul(const Matrix3 &a, const Matrix3 &b, Matrix3 &out);
  static void _mul(const Matrix3 &a, double s, Matrix3 &out);
  static void _mul(const Matrix3 &a, const Vector3 &v, Vector3 &out);
  static void _mul(const Matrix3 &a, const Vector2 &v, Vector2 &out);
  static void _div(const Matrix3 &a, double s, Matrix3 &out);
  static void _neg(const Matrix3 &a, Matrix3 &out);
  static void _transpose(const Matrix3 &a, Matrix3 &out);
  static void _inverse(const Matrix3 &a, Matrix3 &out);
  static void _identity(Matrix3 &out);
  static void _zero(Matrix3 &out);
  static void _translate(double tx, double ty, Matrix3 &out);
  static void _translate(const Vector2 &t, Matrix3 &out);
  static void _rotateX(double radians, Matrix3 &out);
  static void _rotateY(double radians, Matrix3 &out);
  static void _rotateZ(double radians, Matrix3 &out);
  static void _scale(double sx, double sy, double sz, Matrix3 &out);
  static void _scale(double sx, double sy, Matrix3 &out);
  static void _scale(double s, Matrix3 &out);
  static void _scale(const Vector2 &s, Matrix3 &out);
  static void _scale(const Vector3 &s, Matrix3 &out);

  static void _transformDirection(const Matrix3 &m, const Vector3 &v,
                                  Vector3 &out);
  static void _transformNormal(const Matrix3 &m, const Vector3 &v,
                               Vector3 &out);

  static void _determinant(const Matrix3 &a, double &out);
  static void _trace(const Matrix3 &a, double &out);
  static void _toArray(const Matrix3 &a, double *arr);

  static Matrix3 sum(const Matrix3 &a, const Matrix3 &b);
  static Matrix3 sub(const Matrix3 &a, const Matrix3 &b);
  static Matrix3 mul(const Matrix3 &a, const Matrix3 &b);
  static Matrix3 mul(const Matrix3 &a, double s);
  static Vector3 mul(const Matrix3 &a, const Vector3 &v);
  static Vector2 mul(const Matrix3 &a, const Vector2 &v);
  static Matrix3 div(const Matrix3 &a, double s);
  static Matrix3 neg(const Matrix3 &a);
  static Matrix3 transpose(const Matrix3 &a);
  static Matrix3 inverse(const Matrix3 &a);
  static Matrix3 identity();
  static Matrix3 zero();
  static Matrix3 translate(double tx, double ty);
  static Matrix3 translate(const Vector2 &t);
  static Matrix3 rotateX(double radians);
  static Matrix3 rotateY(double radians);
  static Matrix3 rotateZ(double radians);
  static Matrix3 scale(double sx, double sy, double sz);
  static Matrix3 scale(double sx, double sy);
  static Matrix3 scale(double s);
  static Matrix3 scale(const Vector2 &s);
  static Matrix3 scale(const Vector3 &s);

  static Vector3 transformDirection(const Matrix3 &m, const Vector3 &v);
  static Vector3 transformNormal(const Matrix3 &m, const Vector3 &v);

  static double determinant(const Matrix3 &a);
  static double trace(const Matrix3 &a);
  static double *toArray(const Matrix3 &a);

  Matrix3 sum(const Matrix3 &o) const { return Matrix3::sum(*this, o); }
  Matrix3 sub(const Matrix3 &o) const { return Matrix3::sub(*this, o); }
  Matrix3 mul(const Matrix3 &o) const { return Matrix3::mul(*this, o); }
  Matrix3 mul(double s) const { return Matrix3::mul(*this, s); }
  Vector3 mul(const Vector3 &v) const { return Matrix3::mul(*this, v); }
  Vector2 mul(const Vector2 &v) const { return Matrix3::mul(*this, v); }
  Matrix3 div(double s) const { return Matrix3::div(*this, s); }
  Matrix3 neg() const { return Matrix3::neg(*this); }
  Matrix3 transpose() const { return Matrix3::transpose(*this); }
  Matrix3 inverse() const { return Matrix3::inverse(*this); }

  Vector3 transformDirection(const Vector3 &v) const {
    return Matrix3::transformDirection(*this, v);
  }
  Vector3 transformNormal(const Vector3 &v) const {
    return Matrix3::transformNormal(*this, v);
  }

  double determinant() const { return Matrix3::determinant(*this); }
  double trace() const { return Matrix3::trace(*this); }
  double *toArray() const { return Matrix3::toArray(*this); }

  Matrix3 operator+(const Matrix3 &o) const;
  Matrix3 operator-(const Matrix3 &o) const;
  Matrix3 operator*(const Matrix3 &o) const;
  Matrix3 operator*(double s) const;
  Vector3 operator*(const Vector3 &v) const;
  Vector2 operator*(const Vector2 &v) const;
  Matrix3 operator/(double s) const;
  Matrix3 operator-() const;

  Matrix3 &operator+=(const Matrix3 &o);
  Matrix3 &operator-=(const Matrix3 &o);
  Matrix3 &operator*=(const Matrix3 &o);
  Matrix3 &operator*=(double s);
  Matrix3 &operator/=(double s);

  bool operator==(const Matrix3 &o) const;
  bool operator!=(const Matrix3 &o) const;
};