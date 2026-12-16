#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}
namespace ksys::act {
class Actor;
}

namespace uking {

/// AI tree variable shared by the giant-part behaviours. It stores the target bones and partial
/// animation bone names that are applied to the giant's model for the root, the right and the
/// left part, plus a reference count.
class GiantPartBoneUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(GiantPartBoneUnit, AITreeVariableBase)
public:
    explicit GiantPartBoneUnit(ksys::act::Actor* actor) : mActor(actor) {}

    /// The actor the unit belongs to.
    // 0x08
    ksys::act::Actor* mActor;
    // 0x10
    sead::SafeString mRootPartialBoneName;
    // 0x20
    s32 mRootTargetBone{};
    // 0x24
    bool mRootActive{};

    // 0x28
    sead::SafeString mPartialBoneName0;
    // 0x38
    sead::SafeString mPartialBoneName1;
    // 0x48
    sead::SafeString mPartialBoneName2;
    // 0x58
    s32 mTargetBone{};
    // 0x5c
    bool mPartialActive{};

    // 0x60
    sead::SafeString mLeftPartialBoneName0;
    // 0x70
    sead::SafeString mLeftPartialBoneName1;
    // 0x80
    sead::SafeString mLeftPartialBoneName2;
    // 0x90
    s32 mLeftTargetBone{};
    // 0x94
    bool mLeftActive{};

    /// Number of behaviours that currently use the unit.
    // 0x98
    s32 mRefCount{};
};
KSYS_CHECK_SIZE_NX150(GiantPartBoneUnit, 0xa0);

namespace behavior {

/// Returns the GiantPartBoneUnit stored in @a cell, creating it if the cell is empty.
/// @a out receives the address of the cell on success.
bool getOrCreateGiantPartBoneUnit(void** out, sead::Heap* heap, void* cell,
                                  ksys::act::Actor* actor);

}  // namespace behavior
}  // namespace uking
