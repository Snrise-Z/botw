#include "aal/ShapeCube.h"

#include <gfx/seadPrimitiveRenderer.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "aal/ShapeMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

ShapeCube* ShapeCube::create(const sead::SafeStringBase<char>& name, sead::Heap* heap) {
    ShapeCube* shape = new (heap, 8) ShapeCube(name);
    SystemAccessor::getShapeMgr()->addShape(shape);
    return shape;
}

void ShapeCube::setSize(const sead::Vector3f& size) {
    if (size.x >= 0.0f && size.y >= 0.0f && size.z >= 0.0f)
        mSize = size;
}

void ShapeCube::setVector(const sead::Vector3f& vector) {
    setSize(vector);
}

sead::Vector3f& ShapeCube::getVector() const {
    return mSize;
}

// NON_MATCHING: the rotated up vector is evaluated in X/Y/Z rather than Z/Y/X order, with
// separate loads for some matrix entries. The half-height scaling and offset are unchanged.
void ShapeCube::setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                              bool originAtBase) {
    setSize(size);

    sead::Matrix34f rotation;
    rotation.makeR(rotate);
    setRotate(rotation);

    if (originAtBase)
        mPositionOffset = (rotation * sead::Vector3f::ey) * (size.y * 0.5f);
    else
        mPositionOffset = sead::Vector3f::zero;
}

void ShapeCube::calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const {
    if (!out)
        return;

    // Only the transform is inverted. A zero extent simply clamps that axis to zero.
    sead::Vector3f center;
    getPositionWithOffset(&center);
    sead::Matrix34f matrix = mMatrix;
    matrix.setTranslation(center);

    sead::Matrix34f inverse;
    inverse.setInverse(matrix);
    sead::Vector3f local = inverse * position;
    const sead::Vector3f halfSize = mSize * 0.5f;
    if (sead::Mathf::abs(local.x) <= halfSize.x && sead::Mathf::abs(local.y) <= halfSize.y &&
        sead::Mathf::abs(local.z) <= halfSize.z) {
        *out = position;
        return;
    }

    for (int axis = 0; axis < 3; ++axis) {
        if (local.e[axis] < -halfSize.e[axis])
            local.e[axis] = -halfSize.e[axis];
        else if (local.e[axis] > halfSize.e[axis])
            local.e[axis] = halfSize.e[axis];
    }
    out->setMul(matrix, local);
}

// NON_MATCHING: CubeArg copies the center and size with wider loads and sets both colors once.
// The original writes default colors first, then overwrites both with the supplied color.
void ShapeCube::drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                           f32 /*scale*/) const {
    sead::Vector3f center;
    getPositionWithOffset(&center);
    sead::Matrix34f matrix = mMatrix;
    matrix.setTranslation(center);

    const sead::Matrix34f* saved = drawer.getModelMatrix();
    drawer.setModelMatrix(&matrix);
    drawer.drawWireCube({sead::Vector3f::zero, mSize, color});
    drawer.setModelMatrix(saved);
}

}  // namespace aal
