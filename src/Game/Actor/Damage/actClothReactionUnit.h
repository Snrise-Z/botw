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

/// The set of cloth reactions that are driven by an enemy's state.
class ClothReactionUnit {
public:
    static ClothReactionUnit* make(sead::Heap* heap, ksys::act::Actor* actor);
    virtual ~ClothReactionUnit();

    /// Unbinds the bone handles of the cloth reactions.
    /// The body (0x71006f81f0) has not been decompiled yet.
    void unbindBoneHandles();

    /// Recalculates the cloth reactions that are driven by the actor's ground contact.
    /// The body (0x71006f8484) has not been decompiled yet; only its signature is known.
    void calcGroundUnits();

protected:
    /* 0x08 */ u8 _8[0x10];

public:
    /// The reaction that is driven by the actor's ground contact.
    /* 0x18 */ ClothReactionBgGround* mBgGround = nullptr;

protected:
    /* 0x20 */ u8 _20[0x10];
};
KSYS_CHECK_SIZE_NX150(ClothReactionUnit, 0x30);

}  // namespace uking::act
