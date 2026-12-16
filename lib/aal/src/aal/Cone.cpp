#include "aal/Cone.h"

#include <math/seadMathCalcCommon.h>

namespace aal {

namespace {

bool isZero(const sead::Vector3f& v) {
    return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
}

}  // namespace

Cone::Cone() : mAxis(sead::Vector3f::zero) {
    mInnerAngle = sead::Mathf::pi() / 16.0f;
    mOuterAngle = sead::Mathf::pi() / 8.0f;
    mMatrix.a = {};
    mAngleRange = sead::Mathf::pi() / 16.0f;
}

// NON_MATCHING: only the scheduling of the independent matrix stores and the temporaries of the
// forward direction differ.
void Cone::setActorMatrix(const sead::Matrix34f& matrix) {
    mMatrix = matrix;

    // The cone's central axis is the forward direction of the actor matrix.
    sead::Vector3f front(0.0f, 0.0f, 1.0f);
    front.mul(matrix);
    mAxis = front - matrix.getTranslation();
}

void Cone::getPosition(sead::Vector3f* position) const {
    if (position != nullptr)
        mMatrix.getTranslation(*position);
}

void Cone::setAngle(f32 inner_angle, f32 outer_angle) {
    const f32 outer =
        sead::Mathf::clampMax(sead::Mathf::clampMin(outer_angle, 0.0f), sead::Mathf::pi());
    f32 inner = sead::Mathf::clampMin(inner_angle, 0.0f);
    if (inner > outer)
        inner = outer;

    mInnerAngle = inner;
    mOuterAngle = outer;
    mAngleRange = outer - inner;
}

// NON_MATCHING: one pair of factors of the cross product is multiplied in the opposite
// (commutative) order.
f32 Cone::calcAngle(const sead::Vector3f& position) const {
    if (isZero(mAxis))
        return 0.0f;

    const sead::Vector3f dir = position - mMatrix.getTranslation();

    if (isZero(mAxis) || isZero(dir))
        return 0.0f;

    const f32 dot = mAxis.dot(dir);
    const sead::Vector3f cross = mAxis.cross(dir);
    return sead::Mathf::atan2(cross.length(), dot);
}

f32 Cone::calcRate(const sead::Vector3f& position) const {
    const f32 angle = calcAngle(position);

    if (mInnerAngle >= angle)
        return 0.0f;
    if (!(mOuterAngle < angle))
        return (angle - mInnerAngle) / mAngleRange;

    return 1.0f;
}

// NON_MATCHING: one component of the position is loaded again and the temporaries of the dot and
// cross products are allocated differently.
f32 Cone::calcRateOriginShiftPos(const sead::Vector3f& position) const {
    f32 angle = 0.0f;
    if (!isZero(mAxis) && !isZero(position)) {
        const f32 dot = mAxis.dot(position);
        const sead::Vector3f cross = mAxis.cross(position);
        angle = sead::Mathf::atan2(cross.length(), dot);
    }

    if (mInnerAngle >= angle)
        return 0.0f;
    if (!(mOuterAngle < angle))
        return (angle - mInnerAngle) / mAngleRange;

    return 1.0f;
}

}  // namespace aal
