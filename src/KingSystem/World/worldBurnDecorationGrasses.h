#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

namespace phys {
class RigidBody;
}

namespace world {

/// A grass decoration that reacts to the chemical world, e.g. when it burns.
class BurnDecorationGrasses {
public:
    BurnDecorationGrasses();
    virtual ~BurnDecorationGrasses();

private:
    u64 _08 = 0;                            // 0x08
    phys::RigidBody* mRigidBody = nullptr;  // 0x10
    u8 _18[0x0c];                           // 0x18
    f32 _24 = 1.0f;                         // 0x24
    u64 _28 = 0;                            // 0x28
    u32 _30 = 0;                            // 0x30
    u8 _34[4];                              // 0x34
};
KSYS_CHECK_SIZE_NX150(BurnDecorationGrasses, 0x38);

}  // namespace world
}  // namespace ksys
