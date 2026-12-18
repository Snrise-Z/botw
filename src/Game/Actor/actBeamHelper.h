#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/System/actMessageSenderBeamStart.h"
#include "Game/Actor/System/actMessageSenderBeamStop.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Heap;
namespace act {
class Actor;
}
}  // namespace ksys

namespace uking::act {

/// Owned by the beam actions. It creates the beam actor on demand and lets the action
/// communicate with it (start/stop messages, direction).
class BeamHelper {
public:
    explicit BeamHelper(ksys::act::Actor* actor);
    ~BeamHelper();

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
    // 0x28
    sead::FixedSafeString<64> mBeamBoneName;
    // 0x80
    void* _80;
    // 0x88
    uking::act::MessageSenderBeamStart mBeamStartSender;
    // 0xa0
    uking::act::MessageSenderBeamStop mBeamStopSender;
    // 0xb8
    bool _b8;
};
KSYS_CHECK_SIZE_NX150(BeamHelper, 0xc0);

/// Creates the beam actor for @a helper and makes it follow the actor's bone.
void createBeamActor(BeamHelper* helper, sead::Heap* heap, const sead::SafeString& beam_actor_name,
                     const sead::SafeString& beam_actor_key, const sead::SafeString& bone_name,
                     const sead::Vector3f& muzzle_offset, const sead::Vector3f& beam_dir,
                     f32 beam_range, f32 tail_scale, s32 length_frames);

/// Sends the message that tells the beam actor to start firing.
void sendBeamStartMessage(BeamHelper* helper, bool on_processing_thread);
/// Sends the message that tells the beam actor to stop firing.
void sendBeamStopMessage(BeamHelper* helper, bool on_processing_thread);

/// Per-frame beam actor update hook. The body is empty; the beam actor updates itself during its
/// own calc step.
void updateBeamActor(BeamHelper* helper);

}  // namespace uking::act
