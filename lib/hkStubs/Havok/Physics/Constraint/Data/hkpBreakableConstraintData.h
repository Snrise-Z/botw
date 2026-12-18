#pragma once

#include <Havok/Common/Base/hkBase.h>
#include <Havok/Physics/Constraint/Data/hkpWrappedConstraintData.h>

/// Partial stub. Only the parts used by the game's breakable constraints are modelled.
///
/// Constraint data that breaks when the impulse applied to the constraint exceeds
/// m_breakThreshold.
class hkpBreakableConstraintData : public hkpWrappedConstraintData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpBreakableConstraintData)
    HK_DECLARE_REFLECTION()

    /// Wraps @a data so that the constraint breaks when its impulse exceeds the break threshold.
    explicit hkpBreakableConstraintData(hkpConstraintData* data);

    ConstraintType getType() const override;
    void getConstraintInfo(hkpConstraintData::ConstraintInfo& infoOut) const override;
    hkBool isValid() const override;
    void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const override;

private:
    u8 _20[0x44 - 0x20];  // 0x20

public:
    /// The impulse at which the constraint breaks.
    hkReal m_breakThreshold;  // 0x44

private:
    u8 _48[0x50 - 0x48];  // 0x48
};
static_assert(sizeof(hkpBreakableConstraintData) == 0x50, "Wrong size");
