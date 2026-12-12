#pragma once

#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

// TODO
class PlayerBase : public ksys::act::Actor {
public:
    static bool isGroundForEvent(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool x_42(const ksys::act::ActorLinkConstDataAccess& accessor);
    static bool isAttackActionActiveMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    // FIXME: name for x and name+type for y
    void switchEquipment(const sead::SafeString& slot, int frames, int x = -1,
                         const uintptr_t& y = {});

    // FIXME: name for x
    void setExtraLife(s32 extra_life, f32 x);

    // The player fields below 0xc58 have not been decompiled yet.
    u8 _840[0x418];  // 0x840

    // Guards mFlags while equipment actors are being (re)created.
    sead::CriticalSection mEquipChangeLock;  // 0xc58

    // bit 0x20 is set once the equipment change request was handed off to the game.
    u32 mFlags;  // 0xc98

    // Fields not used by switchEquipment have not been decompiled yet.
    u8 _c9c[0x21c];  // 0xc9c

    // Guards the pending equipment change requests below.
    sead::CriticalSection mPendingEquipChangeLock;  // 0xeb8

    // Equipment actor names that are queued up to be equipped, indexed by CreateEquipmentSlot.
    sead::FixedSafeString<64> mPendingEquipChangeNames[6];  // 0xef8

    // Number of frames (or delay) to wait before each queued change is applied.
    s32 mPendingEquipChangeFrames[6];  // 0x1108

    // Set when a weapon (sword/shield/bow) change request is pending; indexed by the weapon slots.
    bool mPendingWeaponChangeFlags[3];  // 0x1120
    u8 _1123;                           // 0x1123

    // Extra value carried by a pending weapon change request. The original stores these unaligned.
    u64 mPendingWeaponChangeValueSword __attribute__((packed));   // 0x1124
    u64 mPendingWeaponChangeValueShield __attribute__((packed));  // 0x112c
    u64 mPendingWeaponChangeValueBow __attribute__((packed));     // 0x1134
};

}  // namespace uking::act
