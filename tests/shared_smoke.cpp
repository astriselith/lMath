#include "Math.hpp"
#include "Vector3.hpp"
#include "Quaternion.hpp"
#include <cmath>

int main() {
    if (std::fabs(Math::wrapAngle(Math::PI + 0.25) - (-Math::PI + 0.25)) > 1e-9) return 1;
    Vector3D x(1.0, 0.0, 0.0);
    Vector3D y(0.0, 1.0, 0.0);
    Vector3D z = x.cross(y);
    if (std::fabs(z.x) > 1e-9 || std::fabs(z.y) > 1e-9 || std::fabs(z.z - 1.0) > 1e-9) return 2;
    QuaternionD q = QuaternionD::_identity();
    Vector3D unchanged = q.rotate(x);
    if (!unchanged.equals(x)) return 3;
    return 0;
}
