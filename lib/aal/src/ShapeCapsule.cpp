#include "aal/ShapeCapsule.h"

#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "KingSystem/Utils/seadCapsule.h"
#include "KingSystem/Utils/seadGeometry.h"
#include "KingSystem/Utils/seadRendering.h"
#include "KingSystem/Utils/seadSegment.h"
#include "aal/ShapeMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

ShapeCapsule* ShapeCapsule::create(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    ShapeCapsule* shape = new (heap, 8) ShapeCapsule(name);
    SystemAccessor::getShapeMgr()->addShape(shape);
    return shape;
}

void ShapeCapsule::setRadius(f32 radius) {
    if (radius >= 0.0f)
        mRadius = radius;
}

f32 ShapeCapsule::getRadius() const {
    return mRadius;
}

void ShapeCapsule::setVector(const sead::Vector3f& vector) {
    mVector = vector;
}

sead::Vector3f& ShapeCapsule::getVector() const {
    return mVector;
}

// NON_MATCHING: An independent rotation product is evaluated earlier and the axis and offset use
// different registers. The radius and vector setters still bracket the same length calculation.
void ShapeCapsule::setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                                 bool originAtBase) {
    const f32 radius = size.x * 0.5f;
    setRadius(radius);

    sead::Matrix34f rotation;
    rotation.makeR(rotate);

    // The height includes both end caps. A short capsule collapses to a sphere.
    sead::Vector3f axis = sead::Vector3f::ey;
    const f32 length = sead::Mathf::clampMin(size.y - size.x, 0.0f);
    if (length == 0.0f) {
        setVector(sead::Vector3f::zero);
    } else {
        axis *= length;
        axis.mul(rotation);
        setVector(axis);
    }

    const sead::Vector3f offset =
        originAtBase ? sead::Vector3f::ey * radius : sead::Vector3f::ey * -0.5f * length;
    mPositionOffset.setMul(rotation, offset);
}

static sead::Vector3f getWorldAxis(const sead::Matrix34f& matrix, const sead::Vector3f& axis) {
    sead::Matrix34f rotation = matrix;
    rotation.setTranslation(sead::Vector3f::zero);
    sead::Vector3f direction = axis;
    direction.mul(rotation);
    return direction;
}

void ShapeCapsule::calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const {
    if (!out)
        return;

    sead::Vector3f base;
    getPositionWithOffset(&base);
    sead::Vector3f center;
    if (mVector == sead::Vector3f(0.0f, 0.0f, 0.0f)) {
        center = base;
    } else {
        const sead::Vector3f axis = getWorldAxis(mMatrix, mVector);
        sead::Vector3f tip = base;
        tip += axis;
        const sead::Segment<sead::Vector3f> segment(base, tip);
        f32 t;
        sead::Geometry::calcSquaredDistancePointToSegment(position, segment, &t);
        center = base + axis * t;
    }

    const sead::Vector3f delta = position - center;
    const f32 distance = delta.length();
    if (distance <= mRadius)
        *out = position;
    else
        *out = center + delta * (mRadius / distance);
}

void ShapeCapsule::drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                              f32 /*scale*/) const {
    sead::Vector3f base;
    getPositionWithOffset(&base);
    const sead::Vector3f axis = getWorldAxis(mMatrix, mVector);
    const sead::Vector3f tip = base + axis;
    const sead::Segment<sead::Vector3f> segment(base, tip);
    const sead::Capsule3f capsule(segment.p0, segment.p1, getRadius());
    sead::Rendering::draw(&drawer, capsule, color);
}

}  // namespace aal
