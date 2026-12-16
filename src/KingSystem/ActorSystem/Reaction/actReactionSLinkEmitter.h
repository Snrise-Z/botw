#pragma once

#include <math/seadVector.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/Reaction/actSLinkEmitter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::reaction {

class ReactionEmitSlotTable;

/// Emits sound links for reaction contacts.
class ReactionSLinkEmitter {
public:
    ReactionSLinkEmitter();
    virtual ~ReactionSLinkEmitter();

    /// Emits the "OutCarryBoxLand" sound link reaction for an actor that left a carry box.
    /// Returns whether a reaction was emitted (0x7100ec8c30).
    bool emitOutCarryBoxLand(act::Actor* actor);

private:
    /// Reaction actors that the emitter can emit sound links through.
    /* 0x08 */ act::Actor* mFieldProc = nullptr;
    /* 0x10 */ act::Actor* mHitProc = nullptr;
    /* 0x18 */ act::Actor* mPlayerFootStepProc = nullptr;
    /// Sound link handle for the "GrassCut" emission, cached between updates.
    /* 0x20 */ xlink2::HandleSLink mGrassCutHandle;
    /* 0x30 */ SLinkEmitter mEmitter;
    /* 0xe8 */ ReactionEmitSlotTable* mEmitSlotTable = nullptr;
    /* 0xf0 */ sead::Vector3f mEmitPos = sead::Vector3f::zero;
    /* 0xfc */ f32 mBushTrackSpeed = 0.0f;
    /* 0x100 */ bool mHasEmitted = false;
    /// Whether the reaction is a footstep (as opposed to a landing).
    /* 0x101 */ bool mIsPlayerFootStep = false;
    /* 0x102 */ bool mSkipFootStepSound = false;
    /* 0x103 */ u8 mHolyWallHitCooldown = 0;
    /// Per-frame bitmask of the reaction kinds that have already emitted this update.
    /* 0x104 */ u8 mEmittedReactionMask = 0;
    /// Pending emission counters, summed to cap the number of simultaneous emissions.
    /* 0x108 */ u32 mEmitCounters[2] = {};
    /* 0x110 */ u32 mTimers[4] = {};
};
KSYS_CHECK_SIZE_NX150(ReactionSLinkEmitter, 0x120);

}  // namespace ksys::reaction
