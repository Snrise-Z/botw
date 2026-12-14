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

void getMtxRotationVec(sead::Vector3f* out, const sead::Matrix33f& from, const sead::Matrix33f& to,
                       const sead::Vector3f& fallback_axis) {
    sead::Matrix33f inv;
    inv.setInverse(from);

    sead::Matrix33f rel;
    rel.setMul(inv, to);

    sead::Quatf quat;
    rel.toQuat(quat);
    quat.normalize();

    sead::Vector3f axis(quat.x, quat.y, quat.z);
    axis.normalize();

    if (quat.w < 0.0f)
        axis.negate();

    const f32 axis_len = axis.normalize();

    f32 angle;
    if (axis_len <= 0.001f) {
        axis = fallback_axis;
        angle = 0.0f;
    } else {
        angle = 2.0f * std::acos(std::min(std::fabs(quat.w), 1.0f));
    }

    *out = axis * angle;
}

}  // namespace ksys::util
