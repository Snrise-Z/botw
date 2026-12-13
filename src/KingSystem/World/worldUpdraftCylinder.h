#pragma once

#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace phys {
class CylinderRigidBody;
}  // namespace phys

namespace world {

class ElementDirectionalWind;

/// A cylindrical updraft managed by the chemical manager.
class UpdraftCylinder {
public:
    UpdraftCylinder();
    virtual ~UpdraftCylinder();

private:
    ElementDirectionalWind* mElement = nullptr;     // 0x08
    phys::CylinderRigidBody* mRigidBody = nullptr;  // 0x10
    sead::Vector3f mPosition;                       // 0x18
    f32 mHeight = 1.0f;                             // 0x24
    f32 mRadius = 1.0f;                             // 0x28
};
KSYS_CHECK_SIZE_NX150(UpdraftCylinder, 0x30);

}  // namespace world
}  // namespace ksys
