#pragma once

#include "KingSystem/Chemical/chmObjectSet.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/World/worldChemicalUserTag.h"

namespace ksys {

namespace phys {
class RigidBody;
}

namespace world {

class ActorWorldInfo;

/// A far chemical object. It owns the physics body and world info for one actor's chemical state.
class ChemicalFarObj {
public:
    virtual ~ChemicalFarObj();

private:
    u32 _08;                      // 0x08
    u32 _0c;                      // 0x0c
    chm::ObjectSet mObjectSet;    // 0x10
    u8 _98[0x20];                 // 0x98
    phys::RigidBody* mRigidBody;  // 0xb8
    ChemicalUserTag mUserTag;     // 0xc0
    u64 _c8;                      // 0xc8
    ActorWorldInfo* mWorldInfo;   // 0xd0
    u8 _d8[8];                    // 0xd8
};
KSYS_CHECK_SIZE_NX150(ChemicalFarObj, 0xe0);

}  // namespace world
}  // namespace ksys
