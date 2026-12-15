#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "aal/IUnifiable.h"
#include "aal/NamedObj.h"

namespace aal {

class Listener;

/// A sound shape. Only the members used by decompiled code are modelled for now.
class Shape : public NamedObj, public IUnifiable {
    SEAD_RTTI_BASE(Shape)
public:
    /// Releases the resources owned by this shape.
    void destroy();

    /// Updates the shape's position unless the shape's position is locked.
    void setPosition(const sead::Vector3f& position);

    /// Updates the shape's transform from the given actor matrix.
    void setActorMatrix(const sead::Matrix34f& matrix);

    virtual void setShapeParam(const sead::Vector3f& vec1, const sead::Vector3f& vec2, bool flag) {}
    virtual void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const = 0;
    virtual void setRadius(f32 radius) {}
    virtual f32 getRadius() const { return 0.0f; }
    virtual void setVector(const sead::Vector3f& vector) {}

    bool calcUnifiablePositions(const Listener& listener, sead::Vector3f* localPos,
                                sead::Vector3f* anglePos) override;

protected:
    // An intermediate base of the shape that has not been modelled yet.
    u8 _40[0x8];  // 0x40

public:
    sead::ListNode mListNode;        // 0x48
    sead::Matrix34f mMatrix;         // 0x58
    sead::Vector3f mPositionOffset;  // 0x88
    /// Bit 0 keeps setPosition() from updating the shape's matrix.
    sead::BitFlag8 mFlags;  // 0x94
};

}  // namespace aal
