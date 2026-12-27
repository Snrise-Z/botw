#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/Damage/actClothReactionBgGround.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

class ClothReactionDamage;
class ClothReactionPlayerMtx;
class ClothReactionWall;

/// The set of cloth reactions that are driven by an enemy's or weapon's state.
class ClothReactionUnit {
public:
    static ClothReactionUnit* make(sead::Heap* heap, ksys::act::Actor* actor);
    virtual ~ClothReactionUnit();

    /// Unbinds the bone handles of the cloth reactions.
    void unbindBoneHandles();

    /// Recalculates the cloth reactions that are driven by the actor's ground contact.
    void calcGroundUnits();

protected:
    /* 0x08 */ ksys::act::Actor* mActor = nullptr;
    /* 0x10 */ ClothReactionDamage* mDamage = nullptr;

public:
    /// The reaction that is driven by the actor's ground contact.
    /* 0x18 */ ClothReactionBgGround* mBgGround = nullptr;

protected:
    /* 0x20 */ ClothReactionWall* mWall = nullptr;
    /* 0x28 */ ClothReactionPlayerMtx* mPlayerMtx = nullptr;
};
KSYS_CHECK_SIZE_NX150(ClothReactionUnit, 0x30);

}  // namespace uking::act
