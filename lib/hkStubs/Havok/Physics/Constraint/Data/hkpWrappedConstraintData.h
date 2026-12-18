#pragma once

#include <Havok/Common/Base/hkBase.h>
#include <Havok/Physics/Constraint/Data/hkpConstraintData.h>

/// Constraint data that wraps another constraint data.
class hkpWrappedConstraintData : public hkpConstraintData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpWrappedConstraintData)
    HK_DECLARE_REFLECTION()

    /// Wraps @a data. A reference to @a data is added.
    explicit hkpWrappedConstraintData(hkpConstraintData* data);

    /// The Havok data of the wrapped constraint.
    hkpConstraintData* m_wrappedConstraintData;  // 0x18
};
static_assert(sizeof(hkpWrappedConstraintData) == 0x20, "Wrong size");
