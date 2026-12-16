#include "aal/ShapeSegment.h"

#include <gfx/seadColor.h>
#include <gfx/seadPrimitiveRenderer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <new>

#include "KingSystem/Utils/seadGeometry.h"
#include "KingSystem/Utils/seadSegment.h"

#include "aal/ShapeMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

ShapeSegment* ShapeSegment::create(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    ShapeSegment* shape = new (heap) ShapeSegment(name);
    SystemAccessor::getShapeMgr()->addShape(shape);
    return shape;
}

ShapeSegment::~ShapeSegment() = default;

// NON_MATCHING: the compiler hoists the Y-axis and size loads ahead of the rotation-matrix
// products and assigns different registers; the computed vector and position offset are identical.
void ShapeSegment::setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                                 bool flag) {
    sead::Matrix34f mtx;
    mtx.makeR(rotate);

    setVector(mtx * (sead::Vector3f::ey * size.y));

    if (flag) {
        mPositionOffset = sead::Vector3f::zero;
    } else {
        mPositionOffset = mtx * (sead::Vector3f::ey * (size.y * -0.5f));
    }
}

// NON_MATCHING: the compiler commutes one operand of the final base + direction addition
// (the z component); the resulting point is identical.
void ShapeSegment::calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const {
    if (out == nullptr)
        return;

    if (mVector.x == 0.0f && mVector.y == 0.0f && mVector.z == 0.0f) {
        getPositionWithOffset(out);
        return;
    }

    sead::Vector3f base;
    getPositionWithOffset(&base);

    // Rotate the segment axis by the shape's orientation, ignoring its position.
    sead::Matrix34f rot = mMatrix;
    rot.setTranslation(sead::Vector3f::zero);
    const sead::Vector3f dir = rot * mVector;

    const sead::Segment<sead::Vector3f> segment(base, base + dir);
    f32 t;
    sead::Geometry::calcSquaredDistancePointToSegment(position, segment, &t);

    *out = base + dir * t;
}

void ShapeSegment::drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                              f32 /*depth*/) const {
    if (mVector.x == 0.0f && mVector.y == 0.0f && mVector.z == 0.0f)
        return;

    sead::Vector3f base;
    getPositionWithOffset(&base);

    // Rotate the segment axis by the shape's orientation, ignoring its position.
    sead::Matrix34f rot = mMatrix;
    rot.setTranslation(sead::Vector3f::zero);
    const sead::Vector3f dir = rot * mVector;

    drawer.drawLine(base, base + dir, color);
}

void ShapeSegment::setVector(const sead::Vector3f& vector) {
    mVector = vector;
}

}  // namespace aal
