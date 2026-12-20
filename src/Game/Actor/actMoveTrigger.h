#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class BaseProc;
}  // namespace ksys::act

namespace uking::act {

/// Payload of the actor message that asks an actor to apply a move trigger force (0x03000014).
///
/// The layout and the meaning of the fields were derived from the functions that use the payload:
/// the initialiser (0x7100d3d3a8), the setter (0x7100d3d3c4), the two request helpers
/// (0x7100d3d40c and 0x7100d3d49c) and the message handler (0x7100d3d500). None of those
/// functions have been decompiled yet; only their signatures are known.
class MoveTrigger {
public:
    /// Resets the payload: no position, scaled velocity, not sent yet.
    void init();

    /// Stores @a velocity. When @a pos is null the receiving actor's centre of mass is used
    /// instead; when @a scale_velocity is set the velocity is scaled by 30 and by the receiving
    /// actor's scale before it is applied. Does nothing once the payload was sent.
    void set(s16 use_pos, const sead::Vector3f& velocity, const sead::Vector3f* pos,
             bool scale_velocity);

    /// Sends the payload to the actor accessed by @a accessor and marks it as sent.
    void sendMessage(ksys::act::Actor* actor, ksys::act::ActorLinkConstDataAccess* accessor,
                     bool apply_flag);

    /// Sends the payload to the actor @a proc points to and marks it as sent.
    void sendMessage(ksys::act::Actor* actor, ksys::act::BaseProc* proc, bool apply_flag);

private:
    /// 0: use the receiving actor's centre of mass; 1: use #mPos.
    s16 mUsePos;  // 0x0
    /// Whether #mVelocity must be scaled by 30 and by the receiving actor's scale.
    u8 mScaleVelocity;  // 0x2
    /// Set once the payload has been sent.
    u8 mIsSent;  // 0x3
    /// Unknown flag forwarded to the receiving actor when the force is applied.
    u8 mApplyFlag;  // 0x4
    /// Velocity to apply.
    sead::Vector3f mVelocity;  // 0x8
    /// Position the force is applied at, used when #mUsePos is set.
    sead::Vector3f mPos;  // 0x14
};
KSYS_CHECK_SIZE_NX150(MoveTrigger, 0x20);

}  // namespace uking::act
