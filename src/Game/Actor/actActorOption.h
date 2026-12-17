#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::act {

/// An actor that can be attached to another actor and that keeps track of the actor it was
/// last attacked by.
class ActorOption : public DynamicActor {
    SEAD_RTTI_OVERRIDE(ActorOption, DynamicActor)
public:
    /// Records where and how another actor attacked this actor, together with that actor's
    /// transform and velocity. The same record is used by other attacker-tracking actors.
    class AttackerInfo {
    public:
        AttackerInfo() {}

        /* 0x00 */ ksys::act::BaseProcLink mLink;
        /* 0x10 */ sead::Matrix34f mMtx = sead::Matrix34f::ident;
        /* 0x40 */ sead::Vector3f mVelocity = sead::Vector3f::zero;
        /* 0x4c */ sead::Vector3f mPreviousPosition = sead::Vector3f::zero;
        /* 0x58 */ u32 mFlags = 0;
        /// Cleared by the attacker-info setters and set once the caller has finished storing
        /// the record.
        /* 0x5c */ bool mIsValid = false;
        /// Set when the attacker is an arrow: its velocity was subtracted from the stored
        /// transform so that the hit position can be reconstructed.
        /* 0x5d */ bool mIsArrow = false;
    };
    KSYS_CHECK_SIZE_NX150(AttackerInfo, 0x60);

    explicit ActorOption(const CreateArg& arg) : DynamicActor(arg) { mJobPriority = 1; }
    ~ActorOption() override;

    static ActorOption* construct(const CreateArg& arg, sead::Heap* heap);

    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    bool shouldUnload(u32* out_reason) override;
    /// Returns the actor this ActorOption is attached to, or null if there is none.
    ksys::act::Actor* getAttachedActor() override;
    /// Returns the actor that last attacked this ActorOption, or null if there is none.
    ksys::act::Actor* getAttackerActor() override;

    /// The actor this ActorOption is attached to. It is also used to look up the attacker actor.
    /* 0xb90 */ ksys::act::BaseProcLink mParentLink;
    /* 0xba0 */ AttackerInfo* mAttackerInfo{};
    /* 0xba8 */ ksys::act::ModelBindInfo* mModelBindInfo{};
};
KSYS_CHECK_SIZE_NX150(ActorOption, 0xbb0);

}  // namespace uking::act
