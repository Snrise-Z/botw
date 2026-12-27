#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"
#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A spherical sound shape.
class ShapeSphere : public Shape {
    SEAD_RTTI_OVERRIDE(ShapeSphere, Shape)
public:
    explicit ShapeSphere(const sead::SafeStringBase<char>& name) : Shape(name) {}

    static ShapeSphere* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);

    void setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                       bool originAtBase) override;
    void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const override;
    void drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                    f32 scale) const override;
    void setRadius(f32 radius) override;
    f32 getRadius() const override;

private:
    f32 mRadius = 1.0f;  // 0xf0
};
KSYS_CHECK_SIZE_NX150(ShapeSphere, 0xf8);

}  // namespace aal
