#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <gfx/seadColor.h>
#include <gfx/seadPrimitiveRenderer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/IUnifiable.h"
#include "aal/NamedObj.h"

namespace aal {

class Listener;
class SpatialCalculator;

/// A sound source with a listener-dependent emission point.
class Shape : public NamedObj, public IUnifiable, public sead::hostio::Node {
    SEAD_RTTI_BASE(Shape)
public:
    Shape(const sead::SafeStringBase<char>& name);
    ~Shape() override;

    /// Releases the resources owned by this shape.
    void destroy();

    /// Updates the shape's position unless the shape's position is locked.
    void setPosition(const sead::Vector3f& position);

    /// Updates the shape's rotation from the rotation part of the given matrix.
    void setRotate(const sead::Matrix34f& matrix);
    void setRotate(const sead::Vector3f& rotate);

    bool calcPositionByListener(const Listener& listener, sead::Vector3f* out) const;
    bool calcPositionForAngle(const Listener& listener, sead::Vector3f* out) const;
    bool usesSeparateAnglePosition() const { return mFlags.isOnBit(2); }

    /// Updates the shape's transform from the given actor matrix.
    void setActorMatrix(const sead::Matrix34f& matrix);

    /// Returns the shape's position, adjusted by its position offset.
    void getPositionWithOffset(sead::Vector3f* out) const;

    virtual void setShapeParam(const sead::Vector3f& vec1, const sead::Vector3f& vec2, bool flag) {}
    virtual void calcPosition(const sead::Vector3f& position, sead::Vector3f* out) const = 0;
    virtual void setRadius(f32 radius) {}
    virtual f32 getRadius() const { return 0.0f; }
    virtual void setVector(const sead::Vector3f& vector) {}
    virtual sead::Vector3f& getVector() const {
        return const_cast<sead::Vector3f&>(sead::Vector3f::zero);
    }
    virtual void setUp(const sead::Vector3f& up) {}
    virtual const sead::Vector3f& getUp() const { return sead::Vector3f::ey; }

    bool calcUnifiablePositions(const Listener& listener, sead::Vector3f* localPos,
                                sead::Vector3f* anglePos) override;
    virtual void drawShape_(sead::PrimitiveDrawer& drawer, const sead::Color4f& color,
                            f32 scale) const {}

public:
    sead::ListNode mListNode;        // 0x48
    sead::Matrix34f mMatrix;         // 0x58
    sead::Vector3f mPositionOffset;  // 0x88
    /// Bits 0 and 1 transfer control of translation and rotation to the spatial calculator.
    /// Bit 2 requests a separate emission point for panning.
    sead::BitFlag8 mFlags;  // 0x94

private:
    friend class SpatialCalculator;

    void attachSpatialCalculator_(SpatialCalculator* calculator);
    void detachSpatialCalculator_(SpatialCalculator* calculator);
    void setActorMatrixFromSpatialCalculator_(const sead::Matrix34f& matrix);

protected:
    /// The spatial calculators currently attached to this shape.
    sead::OffsetList<SpatialCalculator> mSpatialCalculatorList;  // 0x98
    sead::CriticalSection mCriticalSection;                      // 0xb0
};

KSYS_CHECK_SIZE_NX150(Shape, 0xf0);

}  // namespace aal
