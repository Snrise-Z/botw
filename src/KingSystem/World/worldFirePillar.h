#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace phys {
class RigidBody;
}  // namespace phys

namespace world {

/// A pillar of fire used by sensor-expanding actions.
class FirePillar {
public:
    FirePillar();
    virtual ~FirePillar();

private:
    void* _8 = nullptr;                             // 0x08
    phys::RigidBody* mRigidBody = nullptr;          // 0x10
    f32 _18 = 0.0f;                                 // 0x18
    void* _20 = nullptr;                            // 0x20
    sead::Matrix34f mMtx = sead::Matrix34f::ident;  // 0x28
    f32 _58 = 1.0f;                                 // 0x58
    f32 _5c = 1.0f;                                 // 0x5c
    void* _60 = nullptr;                            // 0x60
    f32 _68 = 0.0f;                                 // 0x68
};
KSYS_CHECK_SIZE_NX150(FirePillar, 0x70);

}  // namespace world
}  // namespace ksys
