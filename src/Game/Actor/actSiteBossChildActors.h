#pragma once

#include <container/seadSafeArray.h>

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Manages the child device actors that a site boss spawns.
class SiteBossChildActors {
public:
    /// The number of child device slots managed by a site boss.
    static constexpr s32 cNumChildDevices = 0x14;

    /// Evaluates the child device at @a index and creates it if the conditions are met.
    void updateChildDeviceCreation(s32 index);

    /// Sends the 0x800005C message with @a value to the boss's child device actors.
    void sendMsg800005C(int value);

    /// Sends the 0x800004F message with @a link as the payload to @a count of the boss's child
    /// device actors.
    /// The body (0x710066c540) has not been decompiled yet; only its signature is known.
    void sendMsg800004F(ksys::act::BaseProcLink* link, s32 count);

    /// Puts the child device actor at @a index to sleep.
    void sleepChildDevice(s32 index);

    /// Requests the deletion of the child device actor at @a index.
    void deleteLaterChildDevice(s32 index);

    /// Puts every live child device actor to sleep.
    /// The body (0x710066d094) has not been decompiled yet; only its signature is known.
    void sleepChildLinks();

    /// Requests the deletion of every live child device actor.
    /// The body (0x710066bc04) has not been decompiled yet; only its signature is known.
    void deleteLaterChildLinks();

    /// The fields before the child device handles; the rest of the class has not been decompiled.
    u8 _0[0xa0];
    /// Handles of the child device actors.
    ksys::act::BaseProcHandle mChildDeviceHandles[cNumChildDevices];
    /// Links to the child device actors that have been spawned.
    sead::SafeArray<ksys::act::BaseProcLink, cNumChildDevices> mChildDeviceLinks;
};
KSYS_CHECK_SIZE_NX150(SiteBossChildActors, 0x320);

}  // namespace uking
