#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "aal/Shape.h"

namespace sead {
class Heap;
}

namespace aal {

/// A capsule-like sound shape that spans from one point to another.
/// Only the parts used by decompiled code are modelled.
class ShapeSegment : public Shape {
public:
    /// Creates and registers a shape segment with the given name.
    static ShapeSegment* create(const sead::SafeStringBase<char>& name, sead::Heap* heap);

    void setShapeParam(const sead::Vector3f& vec1, const sead::Vector3f& vec2, bool flag) override;
    void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const override;
    void setVector(const sead::Vector3f& vector) override;

    /// The vector spanning the segment; it can be updated in place.
    sead::Vector3f& getVector() const { return mVector; }

private:
    u8 _98[0x58];                    // 0x98 (members not modelled yet)
    mutable sead::Vector3f mVector;  // 0xf0
};

}  // namespace aal
