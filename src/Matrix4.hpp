#pragma once

#include "Math.hpp"
#include "Vector3.hpp"
#include "Vector4.hpp"

class Matrix4 {
private:
  int _order = Math::Matrix::DEFAULT;

public:
  double m00 = 1.0, m01 = 0.0, m02 = 0.0, m03 = 0.0;
  double m10 = 0.0, m11 = 1.0, m12 = 0.0, m13 = 0.0;
  double m20 = 0.0, m21 = 0.0, m22 = 1.0, m23 = 0.0;
  double m30 = 0.0, m31 = 0.0, m32 = 0.0, m33 = 1.0;

  Matrix4() = default;
  Matrix4(double m00_, double m01_, double m02_, double m03_, double m10_,
          double m11_, double m12_, double m13_, double m20_, double m21_,
          double m22_, double m23_, double m30_, double m31_, double m32_,
          double m33_);

  static void _sum(const Matrix4 &a, const Matrix4 &b, Matrix4 &out);
  static void _sub(const Matrix4 &a, const Matrix4 &b, Matrix4 &out);
  static void _mul(const Matrix4 &a, const Matrix4 &b, Matrix4 &out);
  static void _mul(const Matrix4 &a, double s, Matrix4 &out);
  static void _mul(const Matrix4 &a, const Vector4 &v, Vector4 &out);
  static void _div(const Matrix4 &a, double s, Matrix4 &out);
  static void _neg(const Matrix4 &a, Matrix4 &out);
  static void _transpose(const Matrix4 &a, Matrix4 &out);
  static void _inverse(const Matrix4 &a, Matrix4 &out);
  static void _identity(Matrix4 &out);
  static void _zero(Matrix4 &out);
  static void _translate(double tx, double ty, double tz, Matrix4 &out);
  static void _translate(const Vector3 &t, Matrix4 &out);
  static void _scale(double sx, double sy, double sz, Matrix4 &out);
  static void _scale(double s, Matrix4 &out);
  static void _scale(const Vector3 &s, Matrix4 &out);
  static void _rotateX(double radians, Matrix4 &out);
  static void _rotateY(double radians, Matrix4 &out);
  static void _rotateZ(double radians, Matrix4 &out);
  static void _rotate(double radians, const Vector3 &axis, Matrix4 &out);
  static void _perspective(double fovY, double aspect, double zNear,
                           double zFar, Matrix4 &out);
  static void _orthographic(double left, double right, double bottom,
                            double top, double zNear, double zFar,
                            Matrix4 &out);
  static void _lookAt(const Vector3 &eye, const Vector3 &target,
                      const Vector3 &up, Matrix4 &out);

  static void _transformPoint(const Matrix4 &m, const Vector3 &v, Vector3 &out);

  static void _determinant(const Matrix4 &a, double &out);
  static void _trace(const Matrix4 &a, double &out);
  static void _toArray(const Matrix4 &a, double *arr);

  static Matrix4 sum(const Matrix4 &a, const Matrix4 &b);
  static Matrix4 sub(const Matrix4 &a, const Matrix4 &b);
  static Matrix4 mul(const Matrix4 &a, const Matrix4 &b);
  static Matrix4 mul(const Matrix4 &a, double s);
  static Vector4 mul(const Matrix4 &a, const Vector4 &v);
  static Matrix4 div(const Matrix4 &a, double s);
  static Matrix4 neg(const Matrix4 &a);
  static Matrix4 transpose(const Matrix4 &a);
  static Matrix4 inverse(const Matrix4 &a);
  static Matrix4 identity();
  static Matrix4 zero();
  static Matrix4 translate(double tx, double ty, double tz);
  static Matrix4 translate(const Vector3 &t);
  static Matrix4 scale(double sx, double sy, double sz);
  static Matrix4 scale(double s);
  static Matrix4 scale(const Vector3 &s);
  static Matrix4 rotateX(double radians);
  static Matrix4 rotateY(double radians);
  static Matrix4 rotateZ(double radians);
  static Matrix4 rotate(double radians, const Vector3 &axis);
  static Matrix4 perspective(double fovY, double aspect, double zNear,
                             double zFar);
  static Matrix4 orthographic(double left, double right, double bottom,
                              double top, double zNear, double zFar);
  static Matrix4 lookAt(const Vector3 &eye, const Vector3 &target,
                        const Vector3 &up);

  static Vector3 transformPoint(const Matrix4 &m, const Vector3 &v);

  static double determinant(const Matrix4 &a);
  static double trace(const Matrix4 &a);
  static double *toArray(const Matrix4 &a);

  Matrix4 sum(const Matrix4 &o) const { return Matrix4::sum(*this, o); }
  Matrix4 sub(const Matrix4 &o) const { return Matrix4::sub(*this, o); }
  Matrix4 mul(const Matrix4 &o) const { return Matrix4::mul(*this, o); }
  Matrix4 mul(double s) const { return Matrix4::mul(*this, s); }
  Vector4 mul(const Vector4 &v) const { return Matrix4::mul(*this, v); }
  Matrix4 div(double s) const { return Matrix4::div(*this, s); }
  Matrix4 neg() const { return Matrix4::neg(*this); }
  Matrix4 transpose() const { return Matrix4::transpose(*this); }
  Matrix4 inverse() const { return Matrix4::inverse(*this); }

  Vector3 transformPoint(const Vector3 &v) const {
    return Matrix4::transformPoint(*this, v);
  }

  double determinant() const { return Matrix4::determinant(*this); }
  double trace() const { return Matrix4::trace(*this); }
  double *toArray() const { return Matrix4::toArray(*this); }

  Matrix4 operator+(const Matrix4 &o) const;
  Matrix4 operator-(const Matrix4 &o) const;
  Matrix4 operator*(const Matrix4 &o) const;
  Matrix4 operator*(double s) const;
  Vector4 operator*(const Vector4 &v) const;
  Matrix4 operator/(double s) const;
  Matrix4 operator-() const;

  Matrix4 &operator+=(const Matrix4 &o);
  Matrix4 &operator-=(const Matrix4 &o);
  Matrix4 &operator*=(const Matrix4 &o);
  Matrix4 &operator*=(double s);
  Matrix4 &operator/=(double s);

  bool operator==(const Matrix4 &o) const;
  bool operator!=(const Matrix4 &o) const;
};