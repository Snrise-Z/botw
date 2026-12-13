#include "KingSystem/Utils/MathUtil.h"

namespace ksys::util {

void projectOnPlane(sead::Vector3f* out, const sead::Vector3f& v, const sead::Vector3f& normal) {
    // v - normal * (v . normal)
    *out = -(normal * v.dot(normal) - v);
}

}  // namespace ksys::util
