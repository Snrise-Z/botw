#include "KingSystem/Physics/Constraint/physHingeCs.h"

#include <Havok/Physics/Constraint/Data/hkpHingeConstraintData.h>

#include "KingSystem/Physics/physConversions.h"

namespace ksys::phys {

void HingeCs::setInBodySpace(const sead::Vector3f& pivotA, const sead::Vector3f& axisA,
                             const sead::Vector3f& pivotB, const sead::Vector3f& axisB) {
    hkVector4f pivotA4;
    hkVector4f axisA4;
    hkVector4f pivotB4;
    hkVector4f axisB4;
    loadFromVec3(&pivotA4, pivotA);
    loadFromVec3(&axisA4, axisA);
    loadFromVec3(&pivotB4, pivotB);
    loadFromVec3(&axisB4, axisB);
    mData->setInBodySpace(pivotA4, axisA4, pivotB4, axisB4);
}

}  // namespace ksys::phys
