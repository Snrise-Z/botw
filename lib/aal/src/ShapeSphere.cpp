#include "aal/ShapeSphere.h"

#include <gfx/seadPrimitiveRenderer.h>
#include <heap/seadHeap.h>
#include <math/seadMatrix.h>

#include "aal/ShapeMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

ShapeSphere* ShapeSphere::create(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    ShapeSphere* shape = new (heap, 8) ShapeSphere(name);
    SystemAccessor::getShapeMgr()->addShape(shape);
    return shape;
}

void ShapeSphere::setRadius(f32 radius) {
    if (radius >= 0.0f)
        mRadius = radius;
}

f32 ShapeSphere::getRadius() const {
    return mRadius;
}

void ShapeSphere::calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const {
    if (!out)
        return;

    sead::Vector3f center;
    getPositionWithOffset(&center);
    const sead::Vector3f delta = position - center;
    const f32 distance = delta.length();
    if (distance <= mRadius)
        *out = position;
    else
        *out = delta * (mRadius / distance) + center;
}

void ShapeSphere::setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                                bool originAtBase) {
    const f32 radius = size.x * 0.5f;
    setRadius(radius);

    if (originAtBase) {
        const sead::Vector3f offset = sead::Vector3f::ey * radius;
        sead::Matrix34f rotation;
        rotation.makeR(rotate);
        mPositionOffset = rotation * offset;
    } else {
        mPositionOffset = sead::Vector3f::zero;
    }
}

void ShapeSphere::drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                             f32 /*scale*/) const {
    sead::Vector3f center;
    getPositionWithOffset(&center);
    drawer.drawSphere8x16(center, mRadius, color);
}

}  // namespace aal
