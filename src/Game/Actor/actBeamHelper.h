#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// Owned by the beam actions; they only hand it around, initBeamHelper and finalizeBeamActor
/// build it up and tear it down again.
struct BeamHelper {
    // 0x00
    u32 _0;
    // 0x04
    u32 _4;
    // 0x08
    ksys::act::Actor* mActor;
    // 0x10
    sead::Vector3f _10;
    // 0x1c
    sead::Vector3f _1c;
    // 0x28: the beam bone name, a sead::FixedSafeString<64> built by initBeamHelper
    u8 _28[0x58];
    // 0x80
    void* _80;
    // 0x88: the "start firing" sender, a MessageSenderBeamStart built by initBeamHelper
    u8 _88[0x18];
    // 0xa0: the "stop firing" sender, a MessageSenderBeamStop built by initBeamHelper
    u8 _a0[0x18];
    // 0xb8
    bool _b8;
};
KSYS_CHECK_SIZE_NX150(BeamHelper, 0xc0);

/// Builds @a helper in place for @a actor: the beam bone name string, the start/stop message
/// senders and the actor link. Not decompiled yet (0x71006f3044).
void initBeamHelper(BeamHelper* helper, ksys::act::Actor* actor);

/// Deletes the beam actor created for @a helper and releases its actor link.
/// Not decompiled yet (0x71006f3140).
void finalizeBeamActor(BeamHelper* helper);

/// Creates the beam actor for @a helper and makes it follow the actor's bone.
/// Not decompiled yet (0x71006f331c).
void createBeamActor(BeamHelper* helper, sead::Heap* heap, const sead::SafeString& beam_actor_name,
                     const sead::SafeString& beam_actor_key, const sead::SafeString& bone_name,
                     const sead::Vector3f& muzzle_offset, const sead::Vector3f& beam_dir,
                     f32 beam_range, f32 tail_scale, s32 length_frames);

/// Sends the message that tells the beam actor to start firing. Not decompiled yet
/// (0x71006f3a70).
void sendBeamStartMessage(BeamHelper* helper, bool on_processing_thread);

/// Sends the message that tells the beam actor to stop firing. Not decompiled yet
/// (0x71006f3b14).
void sendBeamStopMessage(BeamHelper* helper, bool on_processing_thread);

/// The empty function at 0x71006f3a6c; the beam actions call it at the end of their calc step.
void updateBeamActor(BeamHelper* helper);

/// Requests a collision group sync for the beam actor created for @a helper. Not decompiled yet
/// (0x71006f3b84).
void requestLinkedBeamCollisionGroupSyncMaybe(BeamHelper* helper);

/// Registers the beam actor created for @a helper in the sound shielding area that @a actor is
/// in; the result is cached in the helper so it is only checked once. Not decompiled yet
/// (0x71006f38a4).
bool registerBeamActorInSoundShieldingArea(BeamHelper* helper, ksys::act::Actor* actor);

}  // namespace uking::act
