#include "aal/ShapeCylinder.h"

#include <gfx/seadColor.h>
#include <gfx/seadPrimitiveRenderer.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <math/seadQuat.h>

#include "aal/ShapeMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

ShapeCylinder* ShapeCylinder::create(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    ShapeCylinder* shape = new (heap, 8) ShapeCylinder(name);
    SystemAccessor::getShapeMgr()->addShape(shape);
    return shape;
}

void ShapeCylinder::setRadius(f32 radius) {
    if (radius >= 0.0f)
        mRadius = radius;
}

f32 ShapeCylinder::getRadius() const {
    return mRadius;
}

void ShapeCylinder::setVector(const sead::Vector3f& vector) {
    mVector = vector;
}

sead::Vector3f& ShapeCylinder::getVector() const {
    return mVector;
}

/// Rotates @p vector by the shape's orientation (ignoring its translation).
static sead::Vector3f rotateByShape(const Shape& shape, const sead::Vector3f& vector) {
    sead::Matrix34f rot = shape.mMatrix;
    rot.setTranslation(sead::Vector3f::zero);
    return rot * vector;
}

// NON_MATCHING: the original keeps the up vector and the scaled direction in stack slots and
// orders the independent rotation-matrix products differently; the values written are identical.
void ShapeCylinder::setShapeParam(const sead::Vector3f& vec1, const sead::Vector3f& vec2,
                                  bool flag) {
    setRadius(vec1.x * 0.5f);

    sead::Matrix34f rot;
    rot.makeR(vec2);

    const f32 length = sead::Mathf::clampMin(vec1.y, 0.0f);
    if (length == 0.0f) {
        setVector(sead::Vector3f::zero);
    } else {
        setVector(rot * (sead::Vector3f::ey * length));
    }

    if (flag) {
        mPositionOffset = sead::Vector3f::zero;
    } else {
        mPositionOffset = rot * (sead::Vector3f::ey * -0.5f * length);
    }
}

// NON_MATCHING: for the antipodal case (the axis points exactly opposite the shape's up vector)
// the original builds the half-turn rotation from the up/forward basis vectors, while this version
// folds it to the equivalent diagonal matrix; the clamped result is identical, and the remaining
// difference is instruction scheduling.
void ShapeCylinder::calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const {
    if (!out)
        return;

    sead::Vector3f base;
    getPositionWithOffset(&base);

    if (mVector == sead::Vector3f(0.0f, 0.0f, 0.0f)) {
        *out = base;
        return;
    }

    sead::Vector3f dir = rotateByShape(*this, mVector);
    const f32 length = dir.normalize();

    sead::Quatf quat;
    if (!quat.makeVectorRotation(sead::Vector3f::ey, dir))
        quat.set(0.0f, 1.0f, 0.0f, 0.0f);

    sead::Matrix34f mtx;
    mtx.fromQuat(quat);
    mtx.setTranslation(base);

    sead::Matrix34f inv;
    sead::Matrix34CalcCommon<f32>::inverse(inv, mtx);

    sead::Vector3f local = inv * position;
    local.y = sead::Mathf::clamp(local.y, 0.0f, length);

    sead::Vector3f radial(local.x, 0.0f, local.z);
    const f32 radial_len = radial.length();
    if (radial_len > mRadius) {
        const f32 s = mRadius / radial_len;
        local.x *= s;
        local.z *= s;
    }

    *out = mtx * local;
}

// NON_MATCHING: the original pairs some adjacent matrix stores and orders the independent
// rotation-matrix products differently; the values computed are identical.
void ShapeCylinder::drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                               f32 scale) const {
    sead::Vector3f base;
    getPositionWithOffset(&base);

    if (mVector == sead::Vector3f(0.0f, 0.0f, 0.0f)) {
        drawer.drawSphere8x16(base, scale, color);
        return;
    }

    sead::Vector3f dir = rotateByShape(*this, mVector);
    const sead::Vector3f center = base + dir * 0.5f;
    const f32 length = dir.normalize();

    sead::Quatf quat;
    quat.makeVectorRotation(sead::Vector3f::ey, dir);

    sead::Matrix34f mtx;
    mtx.fromQuat(quat);
    mtx.setTranslation(center);

    sead::Matrix34f* saved = drawer.getModelMatrix();
    drawer.setModelMatrix(&mtx);
    drawer.drawCylinder32(sead::Vector3f::zero, mRadius, length, color);
    drawer.setModelMatrix(saved);
}

}  // namespace aal
