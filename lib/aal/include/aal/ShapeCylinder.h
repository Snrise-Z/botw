#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"
#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A cylindrical sound shape. The cylinder is defined by a centre position, a direction vector
/// (mVector) and a radius (mRadius).
class ShapeCylinder : public Shape {
    SEAD_RTTI_OVERRIDE(ShapeCylinder, Shape)
public:
    ShapeCylinder(const sead::SafeStringBase<char>& name)
        : Shape(name), mVector(sead::Vector3f::ey), mRadius(1.0f) {}

    static ShapeCylinder* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);

    void setShapeParam(const sead::Vector3f& vec1, const sead::Vector3f& vec2, bool flag) override;
    void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const override;
    void drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                    f32 scale) const override;
    void setRadius(f32 radius) override;
    f32 getRadius() const override;
    void setVector(const sead::Vector3f& vector) override;
    sead::Vector3f& getVector() const override;

private:
    u8 _98[0x58];                    // 0x98 (members of the base shape not modelled yet)
    mutable sead::Vector3f mVector;  // 0xf0
    f32 mRadius;                     // 0xfc
};
KSYS_CHECK_SIZE_NX150(ShapeCylinder, 0x100);

}  // namespace aal
