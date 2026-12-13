#pragma once

#include <math/seadMatrix.h>
#include <xlink2/xlink2HandleELink.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace act {
class Actor;
}  // namespace act

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

class ElementChemiFire;

/// A pillar of fire used by sensor-expanding actions.
class FirePillar {
public:
    FirePillar();
    virtual ~FirePillar();

private:
    ElementChemiFire* mElement = nullptr;           // 0x08
    phys::RigidBody* mRigidBody = nullptr;          // 0x10
    u32 mElementType = 0;                           // 0x18
    act::Actor* mActor = nullptr;                   // 0x20
    sead::Matrix34f mMtx = sead::Matrix34f::ident;  // 0x28
    f32 mHeight = 1.0f;                             // 0x58
    f32 mRadius = 1.0f;                             // 0x5c
    xlink2::HandleELink mELink;                     // 0x60
};
KSYS_CHECK_SIZE_NX150(FirePillar, 0x70);

}  // namespace world
}  // namespace ksys
