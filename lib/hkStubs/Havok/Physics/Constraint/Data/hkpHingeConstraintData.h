#pragma once

#include <Havok/Common/Base/Math/hkMath.h>
#include <Havok/Physics/Constraint/Data/hkpConstraintData.h>

class hkpHingeConstraintData : public hkpConstraintData {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpHingeConstraintData)
    HK_DECLARE_REFLECTION()

    /// Set the hinge pivots and twist axes in the local space of the two constrained bodies.
    void setInBodySpace(hkVector4Parameter pivotA, hkVector4Parameter axisA,
                        hkVector4Parameter pivotB, hkVector4Parameter axisB);
};
