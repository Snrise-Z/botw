#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"
#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A sound shape swept out by a sphere along a line segment.
class ShapeCapsule : public Shape {
    SEAD_RTTI_OVERRIDE(ShapeCapsule, Shape)
public:
    explicit ShapeCapsule(const sead::SafeStringBase<char>& name)
        : Shape(name), mVector(sead::Vector3f::ey), mRadius(1.0f) {}

    static ShapeCapsule* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);

    void setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                       bool originAtBase) override;
    void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const override;
    void drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                    f32 scale) const override;
    void setRadius(f32 radius) override;
    f32 getRadius() const override;
    void setVector(const sead::Vector3f& vector) override;
    sead::Vector3f& getVector() const override;

private:
    mutable sead::Vector3f mVector;  // 0xf0
    f32 mRadius;                     // 0xfc
};
KSYS_CHECK_SIZE_NX150(ShapeCapsule, 0x100);

}  // namespace aal
