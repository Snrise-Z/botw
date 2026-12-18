#pragma once

#include <Havok/Common/Base/hkBase.h>
#include <Havok/Physics/Constraint/Data/hkpConstraintData.h>

/// Partial stub. Only the parts used by the game's hinge constraints are modelled.
///
/// Constraint data for a hinge constraint: the two constrained bodies share an axis and can
/// only rotate around it.
class hkpHingeConstraintData : public hkpConstraintData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpHingeConstraintData)
    HK_DECLARE_REFLECTION()

    hkpHingeConstraintData();

    /// Sets the hinge pivots and the twist axes in the local space of the two constrained bodies.
    void setInBodySpace(hkVector4Parameter pivotA, hkVector4Parameter pivotB,
                        hkVector4Parameter axisA, hkVector4Parameter axisB);

    ConstraintType getType() const override;
    void getConstraintInfo(hkpConstraintData::ConstraintInfo& infoOut) const override;
    hkBool isValid() const override;
    void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const override;

private:
    u8 _18[0xe0 - 0x18];  // 0x18
};
static_assert(sizeof(hkpHingeConstraintData) == 0xe0, "Wrong size");
