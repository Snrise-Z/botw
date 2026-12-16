#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A capsule-like sound shape that spans from one point to another.
class ShapeSegment : public Shape {
    SEAD_RTTI_OVERRIDE(ShapeSegment, Shape)
public:
    /// Creates and registers a shape segment with the given name.
    static ShapeSegment* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);

    void setShapeParam(const sead::Vector3f& size, const sead::Vector3f& rotate,
                       bool flag) override;
    void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const override;
    void setVector(const sead::Vector3f& vector) override;
    void drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                    f32 scale) const override;

    /// The vector spanning the segment; it can be updated in place.
    sead::Vector3f& getVector() const override { return mVector; }

protected:
    explicit ShapeSegment(const sead::SafeStringBase<char>& name)
        : Shape(name), mVector(sead::Vector3f::ey) {}

    ~ShapeSegment() override;

    mutable sead::Vector3f mVector;  // 0xf0
};

KSYS_CHECK_SIZE_NX150(ShapeSegment, 0x100);

}  // namespace aal
