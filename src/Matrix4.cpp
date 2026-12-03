#include "Matrix4.hpp"

Matrix4::Matrix4(double m00_, double m01_, double m02_, double m03_,
                 double m10_, double m11_, double m12_, double m13_,
                 double m20_, double m21_, double m22_, double m23_,
                 double m30_, double m31_, double m32_, double m33_)
    : m00(m00_), m01(m01_), m02(m02_), m03(m03_),
      m10(m10_), m11(m11_), m12(m12_), m13(m13_),
      m20(m20_), m21(m21_), m22(m22_), m23(m23_),
      m30(m30_), m31(m31_), m32(m32_), m33(m33_) {}

void Matrix4::_sum(const Matrix4 &a, const Matrix4 &b, Matrix4 &out)
{
    out.m00 = a.m00 + b.m00;
    out.m01 = a.m01 + b.m01;
    out.m02 = a.m02 + b.m02;
    out.m03 = a.m03 + b.m03;
    out.m10 = a.m10 + b.m10;
    out.m11 = a.m11 + b.m11;
    out.m12 = a.m12 + b.m12;
    out.m13 = a.m13 + b.m13;
    out.m20 = a.m20 + b.m20;
    out.m21 = a.m21 + b.m21;
    out.m22 = a.m22 + b.m22;
    out.m23 = a.m23 + b.m23;
    out.m30 = a.m30 + b.m30;
    out.m31 = a.m31 + b.m31;
    out.m32 = a.m32 + b.m32;
    out.m33 = a.m33 + b.m33;
}

void Matrix4::_sub(const Matrix4 &a, const Matrix4 &b, Matrix4 &out)
{
    out.m00 = a.m00 - b.m00;
    out.m01 = a.m01 - b.m01;
    out.m02 = a.m02 - b.m02;
    out.m03 = a.m03 - b.m03;
    out.m10 = a.m10 - b.m10;
    out.m11 = a.m11 - b.m11;
    out.m12 = a.m12 - b.m12;
    out.m13 = a.m13 - b.m13;
    out.m20 = a.m20 - b.m20;
    out.m21 = a.m21 - b.m21;
    out.m22 = a.m22 - b.m22;
    out.m23 = a.m23 - b.m23;
    out.m30 = a.m30 - b.m30;
    out.m31 = a.m31 - b.m31;
    out.m32 = a.m32 - b.m32;
    out.m33 = a.m33 - b.m33;
}

void Matrix4::_mul(const Matrix4 &a, const Matrix4 &b, Matrix4 &out)
{
    double r00 = a.m00 * b.m00 + a.m01 * b.m10 + a.m02 * b.m20 + a.m03 * b.m30;
    double r01 = a.m00 * b.m01 + a.m01 * b.m11 + a.m02 * b.m21 + a.m03 * b.m31;
    double r02 = a.m00 * b.m02 + a.m01 * b.m12 + a.m02 * b.m22 + a.m03 * b.m32;
    double r03 = a.m00 * b.m03 + a.m01 * b.m13 + a.m02 * b.m23 + a.m03 * b.m33;
    double r10 = a.m10 * b.m00 + a.m11 * b.m10 + a.m12 * b.m20 + a.m13 * b.m30;
    double r11 = a.m10 * b.m01 + a.m11 * b.m11 + a.m12 * b.m21 + a.m13 * b.m31;
    double r12 = a.m10 * b.m02 + a.m11 * b.m12 + a.m12 * b.m22 + a.m13 * b.m32;
    double r13 = a.m10 * b.m03 + a.m11 * b.m13 + a.m12 * b.m23 + a.m13 * b.m33;
    double r20 = a.m20 * b.m00 + a.m21 * b.m10 + a.m22 * b.m20 + a.m23 * b.m30;
    double r21 = a.m20 * b.m01 + a.m21 * b.m11 + a.m22 * b.m21 + a.m23 * b.m31;
    double r22 = a.m20 * b.m02 + a.m21 * b.m12 + a.m22 * b.m22 + a.m23 * b.m32;
    double r23 = a.m20 * b.m03 + a.m21 * b.m13 + a.m22 * b.m23 + a.m23 * b.m33;
    double r30 = a.m30 * b.m00 + a.m31 * b.m10 + a.m32 * b.m20 + a.m33 * b.m30;
    double r31 = a.m30 * b.m01 + a.m31 * b.m11 + a.m32 * b.m21 + a.m33 * b.m31;
    double r32 = a.m30 * b.m02 + a.m31 * b.m12 + a.m32 * b.m22 + a.m33 * b.m32;
    double r33 = a.m30 * b.m03 + a.m31 * b.m13 + a.m32 * b.m23 + a.m33 * b.m33;
    out.m00 = r00;
    out.m01 = r01;
    out.m02 = r02;
    out.m03 = r03;
    out.m10 = r10;
    out.m11 = r11;
    out.m12 = r12;
    out.m13 = r13;
    out.m20 = r20;
    out.m21 = r21;
    out.m22 = r22;
    out.m23 = r23;
    out.m30 = r30;
    out.m31 = r31;
    out.m32 = r32;
    out.m33 = r33;
}

void Matrix4::_mul(const Matrix4 &a, double s, Matrix4 &out)
{
    out.m00 = a.m00 * s;
    out.m01 = a.m01 * s;
    out.m02 = a.m02 * s;
    out.m03 = a.m03 * s;
    out.m10 = a.m10 * s;
    out.m11 = a.m11 * s;
    out.m12 = a.m12 * s;
    out.m13 = a.m13 * s;
    out.m20 = a.m20 * s;
    out.m21 = a.m21 * s;
    out.m22 = a.m22 * s;
    out.m23 = a.m23 * s;
    out.m30 = a.m30 * s;
    out.m31 = a.m31 * s;
    out.m32 = a.m32 * s;
    out.m33 = a.m33 * s;
}

void Matrix4::_mul(const Matrix4 &a, const Vector4 &v, Vector4 &out)
{
    double rx = a.m00 * v.x + a.m01 * v.y + a.m02 * v.z + a.m03 * v.w;
    double ry = a.m10 * v.x + a.m11 * v.y + a.m12 * v.z + a.m13 * v.w;
    double rz = a.m20 * v.x + a.m21 * v.y + a.m22 * v.z + a.m23 * v.w;
    double rw = a.m30 * v.x + a.m31 * v.y + a.m32 * v.z + a.m33 * v.w;
    out.x = rx;
    out.y = ry;
    out.z = rz;
    out.w = rw;
}

void Matrix4::_div(const Matrix4 &a, double s, Matrix4 &out)
{
    out.m00 = a.m00 / s;
    out.m01 = a.m01 / s;
    out.m02 = a.m02 / s;
    out.m03 = a.m03 / s;
    out.m10 = a.m10 / s;
    out.m11 = a.m11 / s;
    out.m12 = a.m12 / s;
    out.m13 = a.m13 / s;
    out.m20 = a.m20 / s;
    out.m21 = a.m21 / s;
    out.m22 = a.m22 / s;
    out.m23 = a.m23 / s;
    out.m30 = a.m30 / s;
    out.m31 = a.m31 / s;
    out.m32 = a.m32 / s;
    out.m33 = a.m33 / s;
}

void Matrix4::_neg(const Matrix4 &a, Matrix4 &out)
{
    out.m00 = -a.m00;
    out.m01 = -a.m01;
    out.m02 = -a.m02;
    out.m03 = -a.m03;
    out.m10 = -a.m10;
    out.m11 = -a.m11;
    out.m12 = -a.m12;
    out.m13 = -a.m13;
    out.m20 = -a.m20;
    out.m21 = -a.m21;
    out.m22 = -a.m22;
    out.m23 = -a.m23;
    out.m30 = -a.m30;
    out.m31 = -a.m31;
    out.m32 = -a.m32;
    out.m33 = -a.m33;
}

void Matrix4::_transpose(const Matrix4 &a, Matrix4 &out)
{
    out.m00 = a.m00;
    out.m01 = a.m10;
    out.m02 = a.m20;
    out.m03 = a.m30;
    out.m10 = a.m01;
    out.m11 = a.m11;
    out.m12 = a.m21;
    out.m13 = a.m31;
    out.m20 = a.m02;
    out.m21 = a.m12;
    out.m22 = a.m22;
    out.m23 = a.m32;
    out.m30 = a.m03;
    out.m31 = a.m13;
    out.m32 = a.m23;
    out.m33 = a.m33;
}

void Matrix4::_inverse(const Matrix4 &a, Matrix4 &out)
{
    double s0 = a.m00 * a.m11 - a.m10 * a.m01;
    double s1 = a.m00 * a.m12 - a.m10 * a.m02;
    double s2 = a.m00 * a.m13 - a.m10 * a.m03;
    double s3 = a.m01 * a.m12 - a.m11 * a.m02;
    double s4 = a.m01 * a.m13 - a.m11 * a.m03;
    double s5 = a.m02 * a.m13 - a.m12 * a.m03;

    double c5 = a.m22 * a.m33 - a.m32 * a.m23;
    double c4 = a.m21 * a.m33 - a.m31 * a.m23;
    double c3 = a.m21 * a.m32 - a.m31 * a.m22;
    double c2 = a.m20 * a.m33 - a.m30 * a.m23;
    double c1 = a.m20 * a.m32 - a.m30 * a.m22;
    double c0 = a.m20 * a.m31 - a.m30 * a.m21;

    double det = s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
    if (det == 0.0)
    {
        Matrix4::_identity(out);
        return;
    }
    double inv = 1.0 / det;

    out.m00 = (a.m11 * c5 - a.m12 * c4 + a.m13 * c3) * inv;
    out.m01 = (-a.m01 * c5 + a.m02 * c4 - a.m03 * c3) * inv;
    out.m02 = (a.m31 * s5 - a.m32 * s4 + a.m33 * s3) * inv;
    out.m03 = (-a.m21 * s5 + a.m22 * s4 - a.m23 * s3) * inv;
    out.m10 = (-a.m10 * c5 + a.m12 * c2 - a.m13 * c1) * inv;
    out.m11 = (a.m00 * c5 - a.m02 * c2 + a.m03 * c1) * inv;
    out.m12 = (-a.m30 * s5 + a.m32 * s2 - a.m33 * s1) * inv;
    out.m13 = (a.m20 * s5 - a.m22 * s2 + a.m23 * s1) * inv;
    out.m20 = (a.m10 * c4 - a.m11 * c2 + a.m13 * c0) * inv;
    out.m21 = (-a.m00 * c4 + a.m01 * c2 - a.m03 * c0) * inv;
    out.m22 = (a.m30 * s4 - a.m31 * s2 + a.m33 * s0) * inv;
    out.m23 = (-a.m20 * s4 + a.m21 * s2 - a.m23 * s0) * inv;
    out.m30 = (-a.m10 * c3 + a.m11 * c1 - a.m12 * c0) * inv;
    out.m31 = (a.m00 * c3 - a.m01 * c1 + a.m02 * c0) * inv;
    out.m32 = (-a.m30 * s3 + a.m31 * s1 - a.m32 * s0) * inv;
    out.m33 = (a.m20 * s3 - a.m21 * s1 + a.m22 * s0) * inv;
}

void Matrix4::_identity(Matrix4 &out)
{
    out.m00 = 1.0;
    out.m01 = 0.0;
    out.m02 = 0.0;
    out.m03 = 0.0;
    out.m10 = 0.0;
    out.m11 = 1.0;
    out.m12 = 0.0;
    out.m13 = 0.0;
    out.m20 = 0.0;
    out.m21 = 0.0;
    out.m22 = 1.0;
    out.m23 = 0.0;
    out.m30 = 0.0;
    out.m31 = 0.0;
    out.m32 = 0.0;
    out.m33 = 1.0;
}

void Matrix4::_zero(Matrix4 &out)
{
    out.m00 = 0.0;
    out.m01 = 0.0;
    out.m02 = 0.0;
    out.m03 = 0.0;
    out.m10 = 0.0;
    out.m11 = 0.0;
    out.m12 = 0.0;
    out.m13 = 0.0;
    out.m20 = 0.0;
    out.m21 = 0.0;
    out.m22 = 0.0;
    out.m23 = 0.0;
    out.m30 = 0.0;
    out.m31 = 0.0;
    out.m32 = 0.0;
    out.m33 = 0.0;
}

void Matrix4::_translate(double tx, double ty, double tz, Matrix4 &out)
{
    Matrix4::_identity(out);
    out.m03 = tx;
    out.m13 = ty;
    out.m23 = tz;
}

void Matrix4::_translate(const Vector3 &t, Matrix4 &out)
{
    Matrix4::_translate(t.x, t.y, t.z, out);
}

void Matrix4::_scale(double sx, double sy, double sz, Matrix4 &out)
{
    Matrix4::_identity(out);
    out.m00 = sx;
    out.m11 = sy;
    out.m22 = sz;
}

void Matrix4::_scale(double s, Matrix4 &out)
{
    Matrix4::_scale(s, s, s, out);
}

void Matrix4::_scale(const Vector3 &s, Matrix4 &out)
{
    Matrix4::_scale(s.x, s.y, s.z, out);
}

void Matrix4::_rotateX(double radians, Matrix4 &out)
{
    double c = Math::cos(radians);
    double s = Math::sin(radians);
    Matrix4::_identity(out);
    out.m11 = c;
    out.m12 = -s;
    out.m21 = s;
    out.m22 = c;
}

void Matrix4::_rotateY(double radians, Matrix4 &out)
{
    double c = Math::cos(radians);
    double s = Math::sin(radians);
    Matrix4::_identity(out);
    out.m00 = c;
    out.m02 = s;
    out.m20 = -s;
    out.m22 = c;
}

void Matrix4::_rotateZ(double radians, Matrix4 &out)
{
    double c = Math::cos(radians);
    double s = Math::sin(radians);
    Matrix4::_identity(out);
    out.m00 = c;
    out.m01 = -s;
    out.m10 = s;
    out.m11 = c;
}

void Matrix4::_rotate(double radians, const Vector3 &axis, Matrix4 &out)
{
    Vector3 a = Vector3::normalize(axis);
    double c = Math::cos(radians);
    double s = Math::sin(radians);
    double t = 1.0 - c;
    Matrix4::_identity(out);
    out.m00 = t * a.x * a.x + c;
    out.m01 = t * a.x * a.y - s * a.z;
    out.m02 = t * a.x * a.z + s * a.y;
    out.m10 = t * a.x * a.y + s * a.z;
    out.m11 = t * a.y * a.y + c;
    out.m12 = t * a.y * a.z - s * a.x;
    out.m20 = t * a.x * a.z - s * a.y;
    out.m21 = t * a.y * a.z + s * a.x;
    out.m22 = t * a.z * a.z + c;
}

void Matrix4::_perspective(double fovY, double aspect, double zNear, double zFar, Matrix4 &out)
{
    double f = 1.0 / Math::tan(fovY * 0.5);
    Matrix4::_zero(out);
    out.m00 = f / aspect;
    out.m11 = f;
    out.m22 = zFar / (zNear - zFar);
    out.m23 = (zFar * zNear) / (zNear - zFar);
    out.m32 = -1.0;
}

void Matrix4::_orthographic(double left, double right, double bottom, double top, double zNear, double zFar, Matrix4 &out)
{
    Matrix4::_identity(out);
    out.m00 = 2.0 / (right - left);
    out.m11 = 2.0 / (top - bottom);
    out.m22 = 1.0 / (zNear - zFar);
    out.m30 = -(right + left) / (right - left);
    out.m31 = -(top + bottom) / (top - bottom);
    out.m32 = zNear / (zNear - zFar);
}

void Matrix4::_lookAt(const Vector3 &eye, const Vector3 &target, const Vector3 &up, Matrix4 &out)
{
    Vector3 f = Vector3::normalize(Vector3::sub(target, eye));
    Vector3 s = Vector3::normalize(Vector3::cross(f, up));
    Vector3 u = Vector3::cross(s, f);

    Matrix4::_identity(out);
    out.m00 = s.x;
    out.m10 = s.y;
    out.m20 = s.z;
    out.m01 = -u.x;
    out.m11 = -u.y;
    out.m21 = -u.z;
    out.m02 = -f.x;
    out.m12 = -f.y;
    out.m22 = -f.z;
    out.m03 = -Vector3::dot(s, eye);
    out.m13 = -Vector3::dot(u, eye);
    out.m23 = Vector3::dot(f, eye);
}

void Matrix4::_transformPoint(const Matrix4 &m, const Vector3 &v, Vector3 &out)
{
    out.x = m.m00 * v.x + m.m01 * v.y + m.m02 * v.z + m.m03;
    out.y = m.m10 * v.x + m.m11 * v.y + m.m12 * v.z + m.m13;
    out.z = m.m20 * v.x + m.m21 * v.y + m.m22 * v.z + m.m23;
}

void Matrix4::_determinant(const Matrix4 &a, double &out)
{
    double s0 = a.m00 * a.m11 - a.m10 * a.m01;
    double s1 = a.m00 * a.m12 - a.m20 * a.m02;
    double s2 = a.m00 * a.m13 - a.m30 * a.m03;
    double s3 = a.m01 * a.m12 - a.m20 * a.m11;
    double s4 = a.m01 * a.m13 - a.m30 * a.m11;
    double s5 = a.m02 * a.m13 - a.m30 * a.m12;
    double c5 = a.m22 * a.m33 - a.m32 * a.m23;
    double c4 = a.m21 * a.m33 - a.m31 * a.m23;
    double c3 = a.m21 * a.m32 - a.m31 * a.m22;
    double c2 = a.m20 * a.m33 - a.m30 * a.m23;
    double c1 = a.m20 * a.m32 - a.m30 * a.m22;
    double c0 = a.m20 * a.m31 - a.m30 * a.m21;
    out = s0 * c5 - s1 * c4 + s2 * c3 + s3 * c2 - s4 * c1 + s5 * c0;
}

void Matrix4::_trace(const Matrix4 &a, double &out)
{
    out = a.m00 + a.m11 + a.m22 + a.m33;
}

void Matrix4::_toArray(const Matrix4 &a, double *arr)
{
    arr[0] = a.m00;
    arr[1] = a.m10;
    arr[2] = a.m20;
    arr[3] = a.m30;
    arr[4] = a.m01;
    arr[5] = a.m11;
    arr[6] = a.m21;
    arr[7] = a.m31;
    arr[8] = a.m02;
    arr[9] = a.m12;
    arr[10] = a.m22;
    arr[11] = a.m32;
    arr[12] = a.m03;
    arr[13] = a.m13;
    arr[14] = a.m23;
    arr[15] = a.m33;
}

Matrix4 Matrix4::sum(const Matrix4 &a, const Matrix4 &b)
{
    Matrix4 out;
    Matrix4::_sum(a, b, out);
    return out;
}

Matrix4 Matrix4::sub(const Matrix4 &a, const Matrix4 &b)
{
    Matrix4 out;
    Matrix4::_sub(a, b, out);
    return out;
}

Matrix4 Matrix4::mul(const Matrix4 &a, const Matrix4 &b)
{
    Matrix4 out;
    Matrix4::_mul(a, b, out);
    return out;
}

Matrix4 Matrix4::mul(const Matrix4 &a, double s)
{
    Matrix4 out;
    Matrix4::_mul(a, s, out);
    return out;
}

Vector4 Matrix4::mul(const Matrix4 &a, const Vector4 &v)
{
    Vector4 out;
    Matrix4::_mul(a, v, out);
    return out;
}

Matrix4 Matrix4::div(const Matrix4 &a, double s)
{
    Matrix4 out;
    Matrix4::_div(a, s, out);
    return out;
}

Matrix4 Matrix4::neg(const Matrix4 &a)
{
    Matrix4 out;
    Matrix4::_neg(a, out);
    return out;
}

Matrix4 Matrix4::transpose(const Matrix4 &a)
{
    Matrix4 out;
    Matrix4::_transpose(a, out);
    return out;
}

Matrix4 Matrix4::inverse(const Matrix4 &a)
{
    Matrix4 out;
    Matrix4::_inverse(a, out);
    return out;
}

Matrix4 Matrix4::identity()
{
    Matrix4 out;
    Matrix4::_identity(out);
    return out;
}

Matrix4 Matrix4::zero()
{
    Matrix4 out;
    Matrix4::_zero(out);
    return out;
}

Matrix4 Matrix4::translate(double tx, double ty, double tz)
{
    Matrix4 out;
    Matrix4::_translate(tx, ty, tz, out);
    return out;
}

Matrix4 Matrix4::translate(const Vector3 &t)
{
    Matrix4 out;
    Matrix4::_translate(t, out);
    return out;
}

Matrix4 Matrix4::scale(double sx, double sy, double sz)
{
    Matrix4 out;
    Matrix4::_scale(sx, sy, sz, out);
    return out;
}

Matrix4 Matrix4::scale(double s)
{
    Matrix4 out;
    Matrix4::_scale(s, out);
    return out;
}

Matrix4 Matrix4::scale(const Vector3 &s)
{
    Matrix4 out;
    Matrix4::_scale(s, out);
    return out;
}

Matrix4 Matrix4::rotateX(double radians)
{
    Matrix4 out;
    Matrix4::_rotateX(radians, out);
    return out;
}

Matrix4 Matrix4::rotateY(double radians)
{
    Matrix4 out;
    Matrix4::_rotateY(radians, out);
    return out;
}

Matrix4 Matrix4::rotateZ(double radians)
{
    Matrix4 out;
    Matrix4::_rotateZ(radians, out);
    return out;
}

Matrix4 Matrix4::rotate(double radians, const Vector3 &axis)
{
    Matrix4 out;
    Matrix4::_rotate(radians, axis, out);
    return out;
}

Matrix4 Matrix4::perspective(double fovY, double aspect, double zNear, double zFar)
{
    Matrix4 out;
    Matrix4::_perspective(fovY, aspect, zNear, zFar, out);
    return out;
}

Matrix4 Matrix4::orthographic(double left, double right, double bottom, double top, double zNear, double zFar)
{
    Matrix4 out;
    Matrix4::_orthographic(left, right, bottom, top, zNear, zFar, out);
    return out;
}

Matrix4 Matrix4::lookAt(const Vector3 &eye, const Vector3 &target, const Vector3 &up)
{
    Matrix4 out;
    Matrix4::_lookAt(eye, target, up, out);
    return out;
}

Vector3 Matrix4::transformPoint(const Matrix4 &m, const Vector3 &v)
{
    Vector3 out;
    Matrix4::_transformPoint(m, v, out);
    return out;
}

double Matrix4::determinant(const Matrix4 &a)
{
    double out;
    Matrix4::_determinant(a, out);
    return out;
}

double Matrix4::trace(const Matrix4 &a)
{
    double out;
    Matrix4::_trace(a, out);
    return out;
}

double *Matrix4::toArray(const Matrix4 &a)
{
    double *arr = new double[16];
    Matrix4::_toArray(a, arr);
    return arr;
}

Matrix4 Matrix4::sum(const Matrix4 &o) const { return Matrix4::sum(*this, o); }
Matrix4 Matrix4::sub(const Matrix4 &o) const { return Matrix4::sub(*this, o); }
Matrix4 Matrix4::mul(const Matrix4 &o) const { return Matrix4::mul(*this, o); }
Matrix4 Matrix4::mul(double s) const { return Matrix4::mul(*this, s); }
Vector4 Matrix4::mul(const Vector4 &v) const { return Matrix4::mul(*this, v); }
Matrix4 Matrix4::div(double s) const { return Matrix4::div(*this, s); }
Matrix4 Matrix4::neg() const { return Matrix4::neg(*this); }
Matrix4 Matrix4::transpose() const { return Matrix4::transpose(*this); }
Matrix4 Matrix4::inverse() const { return Matrix4::inverse(*this); }

Vector3 Matrix4::transformPoint(const Vector3 &v) const { return Matrix4::transformPoint(*this, v); }

double Matrix4::determinant() const { return Matrix4::determinant(*this); }
double Matrix4::trace() const { return Matrix4::trace(*this); }
double *Matrix4::toArray() const { return Matrix4::toArray(*this); }

Matrix4 Matrix4::operator+(const Matrix4 &o) const { return Matrix4::sum(*this, o); }
Matrix4 Matrix4::operator-(const Matrix4 &o) const { return Matrix4::sub(*this, o); }
Matrix4 Matrix4::operator*(const Matrix4 &o) const { return Matrix4::mul(*this, o); }
Matrix4 Matrix4::operator*(double s) const { return Matrix4::mul(*this, s); }
Vector4 Matrix4::operator*(const Vector4 &v) const { return Matrix4::mul(*this, v); }
Matrix4 Matrix4::operator/(double s) const { return Matrix4::div(*this, s); }
Matrix4 Matrix4::operator-() const { return Matrix4::neg(*this); }

Matrix4 &Matrix4::operator+=(const Matrix4 &o)
{
    Matrix4::_sum(*this, o, *this);
    return *this;
}

Matrix4 &Matrix4::operator-=(const Matrix4 &o)
{
    Matrix4::_sub(*this, o, *this);
    return *this;
}

Matrix4 &Matrix4::operator*=(const Matrix4 &o)
{
    Matrix4::_mul(*this, o, *this);
    return *this;
}

Matrix4 &Matrix4::operator*=(double s)
{
    Matrix4::_mul(*this, s, *this);
    return *this;
}

Matrix4 &Matrix4::operator/=(double s)
{
    Matrix4::_div(*this, s, *this);
    return *this;
}

bool Matrix4::operator==(const Matrix4 &o) const
{
    return m00 == o.m00 && m01 == o.m01 && m02 == o.m02 && m03 == o.m03 && m10 == o.m10 && m11 == o.m11 && m12 == o.m12 && m13 == o.m13 && m20 == o.m20 && m21 == o.m21 && m22 == o.m22 && m23 == o.m23 && m30 == o.m30 && m31 == o.m31 && m32 == o.m32 && m33 == o.m33;
}

bool Matrix4::operator!=(const Matrix4 &o) const
{
    return !(*this == o);
}