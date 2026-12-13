#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <xlink2/xlink2HandleELink.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace phys {
class RigidBody;
}

namespace world {

class ElementChemiFire;

/// A grass decoration that reacts to the chemical world, e.g. when it burns.
class BurnDecorationGrasses {
public:
    BurnDecorationGrasses();
    virtual ~BurnDecorationGrasses();

private:
    ElementChemiFire* mElement = nullptr;   // 0x08
    phys::RigidBody* mRigidBody = nullptr;  // 0x10
    sead::Vector3f mPosition;               // 0x18
    f32 mScale = 1.0f;                      // 0x24
    xlink2::HandleELink mELink;             // 0x28
};
KSYS_CHECK_SIZE_NX150(BurnDecorationGrasses, 0x38);

}  // namespace world
}  // namespace ksys
