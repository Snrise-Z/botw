#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// NPC actor.
/// TODO: incomplete. Only the members needed so far are declared, and the intermediate
/// NPCBase base class is not decompiled yet.
class NPC : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(NPC, ksys::act::Actor)
public:
    /// Returns the NPC's parts actor list.
    ksys::act::ActorParts* getPartsActorList() final override { return &mPartsActorList; }

private:
    // Actor's trailing padding is reused by the derived class, so this region starts at 0x83c.
    u8 _83c[0x7d];  // 0x83c

public:
    /// Set while the NPC is at the rain anchor it walked to.
    u8 mIsAtRainAnchor;  // 0x8b9

private:
    u8 _8ba[0x1b6];  // 0x8ba

public:
    /// Path of the AI action the NPC is currently running, as cached by the game.
    sead::SafeString mCurrentActionPath;  // 0xa70

private:
    u8 _a80[0x1f4];  // 0xa80

public:
    /// The NPC's current terror level.
    s32 mTerrorLevel;  // 0xc74

private:
    u8 _c78[0x330];  // 0xc78

public:
    /// The NPC's parts actor list.
    ksys::act::ActorParts mPartsActorList;  // 0xfa8

private:
    u8 _fc0[0x28];  // 0xfc0

public:
    /// NPC state flags. Bit 19 marks the NPC as asleep, bit 20 as awakened.
    u32 mFlags;  // 0xfe8

private:
    u8 _fec[0x44];  // 0xfec

public:
    /// Pointer to a flag that the AI sets while the NPC must keep its scheduled node.
    bool* mKeepScheduleNodeFlag;  // 0x1030

private:
    u8 _1038[0x28];  // 0x1038

public:
    /// Non-zero while the NPC must not equip a weapon.
    s32 mWeaponEquipState;  // 0x1060

private:
    u8 _1064[0x19c];  // 0x1064
};
KSYS_CHECK_SIZE_NX150(NPC, 0x1200);

/// Returns whether the NPC accessed by @a accessor can guard with its shield.
bool accNpcCanGuardWithShield(const ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
