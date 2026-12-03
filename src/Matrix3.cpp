#include "Matrix3.hpp"

Matrix3::Matrix3(double m00_, double m01_, double m02_,
                 double m10_, double m11_, double m12_,
                 double m20_, double m21_, double m22_)
    : m00(m00_), m01(m01_), m02(m02_),
      m10(m10_), m11(m11_), m12(m12_),
      m20(m20_), m21(m21_), m22(m22_) {}

void Matrix3::_sum(const Matrix3 &a, const Matrix3 &b, Matrix3 &out)
{
    out.m00 = a.m00 + b.m00;
    out.m01 = a.m01 + b.m01;
    out.m02 = a.m02 + b.m02;
    out.m10 = a.m10 + b.m10;
    out.m11 = a.m11 + b.m11;
    out.m12 = a.m12 + b.m12;
    out.m20 = a.m20 + b.m20;
    out.m21 = a.m21 + b.m21;
    out.m22 = a.m22 + b.m22;
}

void Matrix3::_sub(const Matrix3 &a, const Matrix3 &b, Matrix3 &out)
{
    out.m00 = a.m00 - b.m00;
    out.m01 = a.m01 - b.m01;
    out.m02 = a.m02 - b.m02;
    out.m10 = a.m10 - b.m10;
    out.m11 = a.m11 - b.m11;
    out.m12 = a.m12 - b.m12;
    out.m20 = a.m20 - b.m20;
    out.m21 = a.m21 - b.m21;
    out.m22 = a.m22 - b.m22;
}

void Matrix3::_mul(const Matrix3 &a, const Matrix3 &b, Matrix3 &out)
{
    double r00 = a.m00 * b.m00 + a.m01 * b.m10 + a.m02 * b.m20;
    double r01 = a.m00 * b.m01 + a.m01 * b.m11 + a.m02 * b.m21;
    double r02 = a.m00 * b.m02 + a.m01 * b.m12 + a.m02 * b.m22;
    double r10 = a.m10 * b.m00 + a.m11 * b.m10 + a.m12 * b.m20;
    double r11 = a.m10 * b.m01 + a.m11 * b.m11 + a.m12 * b.m21;
    double r12 = a.m10 * b.m02 + a.m11 * b.m12 + a.m12 * b.m22;
    double r20 = a.m20 * b.m00 + a.m21 * b.m10 + a.m22 * b.m20;
    double r21 = a.m20 * b.m01 + a.m21 * b.m11 + a.m22 * b.m21;
    double r22 = a.m20 * b.m02 + a.m21 * b.m12 + a.m22 * b.m22;
    out.m00 = r00;
    out.m01 = r01;
    out.m02 = r02;
    out.m10 = r10;
    out.m11 = r11;
    out.m12 = r12;
    out.m20 = r20;
    out.m21 = r21;
    out.m22 = r22;
}

void Matrix3::_mul(const Matrix3 &a, double s, Matrix3 &out)
{
    out.m00 = a.m00 * s;
    out.m01 = a.m01 * s;
    out.m02 = a.m02 * s;
    out.m10 = a.m10 * s;
    out.m11 = a.m11 * s;
    out.m12 = a.m12 * s;
    out.m20 = a.m20 * s;
    out.m21 = a.m21 * s;
    out.m22 = a.m22 * s;
}

void Matrix3::_mul(const Matrix3 &a, const Vector3 &v, Vector3 &out)
{
    double rx = a.m00 * v.x + a.m01 * v.y + a.m02 * v.z;
    double ry = a.m10 * v.x + a.m11 * v.y + a.m12 * v.z;
    double rz = a.m20 * v.x + a.m21 * v.y + a.m22 * v.z;
    out.x = rx;
    out.y = ry;
    out.z = rz;
}

void Matrix3::_mul(const Matrix3 &a, const Vector2 &v, Vector2 &out)
{
    double rx = a.m00 * v.x + a.m01 * v.y + a.m02;
    double ry = a.m10 * v.x + a.m11 * v.y + a.m12;
    out.x = rx;
    out.y = ry;
}

void Matrix3::_div(const Matrix3 &a, double s, Matrix3 &out)
{
    out.m00 = a.m00 / s;
    out.m01 = a.m01 / s;
    out.m02 = a.m02 / s;
    out.m10 = a.m10 / s;
    out.m11 = a.m11 / s;
    out.m12 = a.m12 / s;
    out.m20 = a.m20 / s;
    out.m21 = a.m21 / s;
    out.m22 = a.m22 / s;
}

void Matrix3::_neg(const Matrix3 &a, Matrix3 &out)
{
    out.m00 = -a.m00;
    out.m01 = -a.m01;
    out.m02 = -a.m02;
    out.m10 = -a.m10;
    out.m11 = -a.m11;
    out.m12 = -a.m12;
    out.m20 = -a.m20;
    out.m21 = -a.m21;
    out.m22 = -a.m22;
}

void Matrix3::_transpose(const Matrix3 &a, Matrix3 &out)
{
    out.m00 = a.m00;
    out.m01 = a.m10;
    out.m02 = a.m20;
    out.m10 = a.m01;
    out.m11 = a.m11;
    out.m12 = a.m21;
    out.m20 = a.m02;
    out.m21 = a.m12;
    out.m22 = a.m22;
}

void Matrix3::_inverse(const Matrix3 &a, Matrix3 &out)
{
    double det;
    Matrix3::_determinant(a, det);
    if (det == 0.0)
    {
        Matrix3::_identity(out);
        return;
    }
    double inv = 1.0 / det;
    out.m00 = (a.m11 * a.m22 - a.m12 * a.m21) * inv;
    out.m01 = (a.m02 * a.m21 - a.m01 * a.m22) * inv;
    out.m02 = (a.m01 * a.m12 - a.m02 * a.m11) * inv;
    out.m10 = (a.m12 * a.m20 - a.m10 * a.m22) * inv;
    out.m11 = (a.m00 * a.m22 - a.m02 * a.m20) * inv;
    out.m12 = (a.m02 * a.m10 - a.m00 * a.m12) * inv;
    out.m20 = (a.m10 * a.m21 - a.m11 * a.m20) * inv;
    out.m21 = (a.m01 * a.m20 - a.m00 * a.m21) * inv;
    out.m22 = (a.m00 * a.m11 - a.m01 * a.m10) * inv;
}

void Matrix3::_identity(Matrix3 &out)
{
    out.m00 = 1.0;
    out.m01 = 0.0;
    out.m02 = 0.0;
    out.m10 = 0.0;
    out.m11 = 1.0;
    out.m12 = 0.0;
    out.m20 = 0.0;
    out.m21 = 0.0;
    out.m22 = 1.0;
}

void Matrix3::_zero(Matrix3 &out)
{
    out.m00 = 0.0;
    out.m01 = 0.0;
    out.m02 = 0.0;
    out.m10 = 0.0;
    out.m11 = 0.0;
    out.m12 = 0.0;
    out.m20 = 0.0;
    out.m21 = 0.0;
    out.m22 = 0.0;
}

void Matrix3::_translate(double tx, double ty, Matrix3 &out)
{
    Matrix3::_identity(out);
    out.m02 = tx;
    out.m12 = ty;
}

void Matrix3::_translate(const Vector2 &t, Matrix3 &out)
{
    Matrix3::_translate(t.x, t.y, out);
}

void Matrix3::_rotateX(double radians, Matrix3 &out)
{
    double c = Math::cos(radians);
    double s = Math::sin(radians);
    out.m00 = 1.0;
    out.m01 = 0.0;
    out.m02 = 0.0;
    out.m10 = 0.0;
    out.m11 = c;
    out.m12 = -s;
    out.m20 = 0.0;
    out.m21 = s;
    out.m22 = c;
}

void Matrix3::_rotateY(double radians, Matrix3 &out)
{
    double c = Math::cos(radians);
    double s = Math::sin(radians);
    out.m00 = c;
    out.m01 = 0.0;
    out.m02 = s;
    out.m10 = 0.0;
    out.m11 = 1.0;
    out.m12 = 0.0;
    out.m20 = -s;
    out.m21 = 0.0;
    out.m22 = c;
}

void Matrix3::_rotateZ(double radians, Matrix3 &out)
{
    double c = Math::cos(radians);
    double s = Math::sin(radians);
    out.m00 = c;
    out.m01 = -s;
    out.m02 = 0.0;
    out.m10 = s;
    out.m11 = c;
    out.m12 = 0.0;
    out.m20 = 0.0;
    out.m21 = 0.0;
    out.m22 = 1.0;
}

void Matrix3::_scale(double sx, double sy, double sz, Matrix3 &out)
{
    out.m00 = sx;
    out.m01 = 0.0;
    out.m02 = 0.0;
    out.m10 = 0.0;
    out.m11 = sy;
    out.m12 = 0.0;
    out.m20 = 0.0;
    out.m21 = 0.0;
    out.m22 = sz;
}

void Matrix3::_scale(double sx, double sy, Matrix3 &out)
{
    Matrix3::_scale(sx, sy, 1.0, out);
}

void Matrix3::_scale(double s, Matrix3 &out)
{
    Matrix3::_scale(s, s, s, out);
}

void Matrix3::_scale(const Vector2 &s, Matrix3 &out)
{
    Matrix3::_scale(s.x, s.y, out);
}

void Matrix3::_scale(const Vector3 &s, Matrix3 &out)
{
    Matrix3::_scale(s.x, s.y, s.z, out);
}

void Matrix3::_transformDirection(const Matrix3 &m, const Vector3 &v, Vector3 &out)
{
    out.x = m.m00 * v.x + m.m01 * v.y + m.m02 * v.z;
    out.y = m.m10 * v.x + m.m11 * v.y + m.m12 * v.z;
    out.z = m.m20 * v.x + m.m21 * v.y + m.m22 * v.z;
}

void Matrix3::_transformNormal(const Matrix3 &m, const Vector3 &v, Vector3 &out)
{
    Matrix3::_transformDirection(m, v, out);
    double len = out.length();
    if (len > 0.0)
        out /= len;
}

void Matrix3::_determinant(const Matrix3 &a, double &out)
{
    out = a.m00 * (a.m11 * a.m22 - a.m12 * a.m21) - a.m01 * (a.m10 * a.m22 - a.m12 * a.m20) + a.m02 * (a.m10 * a.m21 - a.m11 * a.m20);
}

void Matrix3::_trace(const Matrix3 &a, double &out)
{
    out = a.m00 + a.m11 + a.m22;
}

void Matrix3::_toArray(const Matrix3 &a, double *arr)
{
    arr[0] = a.m00;
    arr[1] = a.m10;
    arr[2] = a.m20;
    arr[3] = a.m01;
    arr[4] = a.m11;
    arr[5] = a.m21;
    arr[6] = a.m02;
    arr[7] = a.m12;
    arr[8] = a.m22;
}

Matrix3 Matrix3::sum(const Matrix3 &a, const Matrix3 &b)
{
    Matrix3 out;
    Matrix3::_sum(a, b, out);
    return out;
}

Matrix3 Matrix3::sub(const Matrix3 &a, const Matrix3 &b)
{
    Matrix3 out;
    Matrix3::_sub(a, b, out);
    return out;
}

Matrix3 Matrix3::mul(const Matrix3 &a, const Matrix3 &b)
{
    Matrix3 out;
    Matrix3::_mul(a, b, out);
    return out;
}

Matrix3 Matrix3::mul(const Matrix3 &a, double s)
{
    Matrix3 out;
    Matrix3::_mul(a, s, out);
    return out;
}

Vector3 Matrix3::mul(const Matrix3 &a, const Vector3 &v)
{
    Vector3 out;
    Matrix3::_mul(a, v, out);
    return out;
}

Vector2 Matrix3::mul(const Matrix3 &a, const Vector2 &v)
{
    Vector2 out;
    Matrix3::_mul(a, v, out);
    return out;
}

Matrix3 Matrix3::div(const Matrix3 &a, double s)
{
    Matrix3 out;
    Matrix3::_div(a, s, out);
    return out;
}

Matrix3 Matrix3::neg(const Matrix3 &a)
{
    Matrix3 out;
    Matrix3::_neg(a, out);
    return out;
}

Matrix3 Matrix3::transpose(const Matrix3 &a)
{
    Matrix3 out;
    Matrix3::_transpose(a, out);
    return out;
}

Matrix3 Matrix3::inverse(const Matrix3 &a)
{
    Matrix3 out;
    Matrix3::_inverse(a, out);
    return out;
}

Matrix3 Matrix3::identity()
{
    Matrix3 out;
    Matrix3::_identity(out);
    return out;
}

Matrix3 Matrix3::zero()
{
    Matrix3 out;
    Matrix3::_zero(out);
    return out;
}

Matrix3 Matrix3::translate(double tx, double ty)
{
    Matrix3 out;
    Matrix3::_translate(tx, ty, out);
    return out;
}

Matrix3 Matrix3::translate(const Vector2 &t)
{
    Matrix3 out;
    Matrix3::_translate(t, out);
    return out;
}

Matrix3 Matrix3::rotateX(double radians)
{
    Matrix3 out;
    Matrix3::_rotateX(radians, out);
    return out;
}

Matrix3 Matrix3::rotateY(double radians)
{
    Matrix3 out;
    Matrix3::_rotateY(radians, out);
    return out;
}

Matrix3 Matrix3::rotateZ(double radians)
{
    Matrix3 out;
    Matrix3::_rotateZ(radians, out);
    return out;
}

Matrix3 Matrix3::scale(double sx, double sy, double sz)
{
    Matrix3 out;
    Matrix3::_scale(sx, sy, sz, out);
    return out;
}

Matrix3 Matrix3::scale(double sx, double sy)
{
    Matrix3 out;
    Matrix3::_scale(sx, sy, out);
    return out;
}

Matrix3 Matrix3::scale(double s)
{
    Matrix3 out;
    Matrix3::_scale(s, out);
    return out;
}

Matrix3 Matrix3::scale(const Vector2 &s)
{
    Matrix3 out;
    Matrix3::_scale(s, out);
    return out;
}

Matrix3 Matrix3::scale(const Vector3 &s)
{
    Matrix3 out;
    Matrix3::_scale(s, out);
    return out;
}

Vector3 Matrix3::transformDirection(const Matrix3 &m, const Vector3 &v)
{
    Vector3 out;
    Matrix3::_transformDirection(m, v, out);
    return out;
}

Vector3 Matrix3::transformNormal(const Matrix3 &m, const Vector3 &v)
{
    Vector3 out;
    Matrix3::_transformNormal(m, v, out);
    return out;
}

double Matrix3::determinant(const Matrix3 &a)
{
    double out;
    Matrix3::_determinant(a, out);
    return out;
}

double Matrix3::trace(const Matrix3 &a)
{
    double out;
    Matrix3::_trace(a, out);
    return out;
}

double *Matrix3::toArray(const Matrix3 &a)
{
    double *arr = new double[9];
    Matrix3::_toArray(a, arr);
    return arr;
}

Matrix3 Matrix3::sum(const Matrix3 &o) const { return Matrix3::sum(*this, o); }
Matrix3 Matrix3::sub(const Matrix3 &o) const { return Matrix3::sub(*this, o); }
Matrix3 Matrix3::mul(const Matrix3 &o) const { return Matrix3::mul(*this, o); }
Matrix3 Matrix3::mul(double s) const { return Matrix3::mul(*this, s); }
Vector3 Matrix3::mul(const Vector3 &v) const { return Matrix3::mul(*this, v); }
Vector2 Matrix3::mul(const Vector2 &v) const { return Matrix3::mul(*this, v); }
Matrix3 Matrix3::div(double s) const { return Matrix3::div(*this, s); }
Matrix3 Matrix3::neg() const { return Matrix3::neg(*this); }
Matrix3 Matrix3::transpose() const { return Matrix3::transpose(*this); }
Matrix3 Matrix3::inverse() const { return Matrix3::inverse(*this); }

Vector3 Matrix3::transformDirection(const Vector3 &v) const { return Matrix3::transformDirection(*this, v); }
Vector3 Matrix3::transformNormal(const Vector3 &v) const { return Matrix3::transformNormal(*this, v); }

double Matrix3::determinant() const { return Matrix3::determinant(*this); }
double Matrix3::trace() const { return Matrix3::trace(*this); }
double *Matrix3::toArray() const { return Matrix3::toArray(*this); }

Matrix3 Matrix3::operator+(const Matrix3 &o) const { return Matrix3::sum(*this, o); }
Matrix3 Matrix3::operator-(const Matrix3 &o) const { return Matrix3::sub(*this, o); }
Matrix3 Matrix3::operator*(const Matrix3 &o) const { return Matrix3::mul(*this, o); }
Matrix3 Matrix3::operator*(double s) const { return Matrix3::mul(*this, s); }
Vector3 Matrix3::operator*(const Vector3 &v) const { return Matrix3::mul(*this, v); }
Vector2 Matrix3::operator*(const Vector2 &v) const { return Matrix3::mul(*this, v); }
Matrix3 Matrix3::operator/(double s) const { return Matrix3::div(*this, s); }
Matrix3 Matrix3::operator-() const { return Matrix3::neg(*this); }

Matrix3 &Matrix3::operator+=(const Matrix3 &o)
{
    Matrix3::_sum(*this, o, *this);
    return *this;
}

Matrix3 &Matrix3::operator-=(const Matrix3 &o)
{
    Matrix3::_sub(*this, o, *this);
    return *this;
}

Matrix3 &Matrix3::operator*=(const Matrix3 &o)
{
    Matrix3::_mul(*this, o, *this);
    return *this;
}

Matrix3 &Matrix3::operator*=(double s)
{
    Matrix3::_mul(*this, s, *this);
    return *this;
}

Matrix3 &Matrix3::operator/=(double s)
{
    Matrix3::_div(*this, s, *this);
    return *this;
}

bool Matrix3::operator==(const Matrix3 &o) const
{
    return m00 == o.m00 && m01 == o.m01 && m02 == o.m02 && m10 == o.m10 && m11 == o.m11 && m12 == o.m12 && m20 == o.m20 && m21 == o.m21 && m22 == o.m22;
}

bool Matrix3::operator!=(const Matrix3 &o) const
{
    return !(*this == o);
}