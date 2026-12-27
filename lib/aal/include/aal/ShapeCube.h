#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"
#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A box-shaped sound shape. The box is defined by a size vector; the position and rotation come
/// from the base shape.
class ShapeCube : public Shape {
    SEAD_RTTI_OVERRIDE(ShapeCube, Shape)
public:
    ShapeCube(const sead::SafeStringBase<char>& name) : Shape(name) {}

    static ShapeCube* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);

    /// Updates the box size only if all three components are nonnegative.
    void setSize(const sead::Vector3f& size);

    void setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                       bool originAtBase) override;
    void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const override;
    void drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                    f32 scale) const override;
    void setVector(const sead::Vector3f& vector) override;
    sead::Vector3f& getVector() const override;

private:
    mutable sead::Vector3f mSize;  // 0xf0
};
KSYS_CHECK_SIZE_NX150(ShapeCube, 0x100);

}  // namespace aal
