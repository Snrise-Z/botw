#include "KingSystem/Utils/MathUtil.h"

namespace ksys::util {

void projectOnPlane(sead::Vector3f* out, const sead::Vector3f& v, const sead::Vector3f& normal) {
    // v - normal * (v . normal)
    *out = -(normal * v.dot(normal) - v);
}

void makeMtxFromForwardAndUp(sead::Matrix34f* mtx, const sead::Vector3f& forward,
                             const sead::Vector3f& up, const sead::Vector3f& pos) {
    sead::Vector3f right = up.cross(forward);
    right.normalize();

    sead::Vector3f new_forward = right.cross(up);
    new_forward.normalize();

    mtx->setBase(0, right);
    mtx->setBase(1, up);
    mtx->setBase(2, new_forward);
    mtx->setTranslation(pos);
}

}  // namespace ksys::util
