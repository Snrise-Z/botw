#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace sead {
class Heap;
}

namespace aal {
class ShapeSegment;
}

namespace uking::act {

/// Actor base class for the various beam actors (Guardian lasers, ...).
class BeamBase : public DynamicActor {
    SEAD_RTTI_OVERRIDE(BeamBase, DynamicActor)
public:
    explicit BeamBase(const CreateArg& arg);
    ~BeamBase() override;

    bool shouldUnload(u32* out_reason) override;
    void onEnterDelete_() override;
    void onEnterSleep_() override;
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void onPreDeleteStart_(PrepareArg&) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    ksys::act::Actor* getAttackerActor() override;
    void updateMtxFromPhysics() override;
    /// Updates the physical state when the actor enters the calc state.
    void onEnterCalcInit() override;
    /// Moves the beam's origin to the actor's own position before the calc step.
    void preCalc() override;
    /// Applies the collision group that was requested by requestBeamCollisionGroupSyncMaybe.
    void postCalc() override;

    /// Recomputes the source position and updates the beam effect from it.
    virtual void updateFromSource();
    /// Makes @a pos the fixed tail position and detaches the beam from its source.
    virtual void setTailPos(const sead::Vector3f& pos);
    /// Returns the beam's start position (the actor's current position).
    virtual void getStartPos(sead::Vector3f* out);
    /// Resets the beam's current length. The base implementation does nothing.
    virtual void resetLength();

    /// Emits or refreshes the "Tail" effect and sound links.
    void emitTailEffects();
    /// Fades out the effect and sound links and detaches the tail shape.
    void fadeLinks();
    /// Recomputes the beam's start position from the source actor.
    void updateStartPosFromSource();
    /// Recomputes the beam effect from its start position.
    void updateEffectFromStartPosMaybe();

    /// Builds the beam's start matrix from the source actor and bone.
    bool calcStartMtxFromSource(sead::Matrix34f* out);
    /// Orients and scales the tail effect from @a start to @a tail and moves the tail shape.
    void updateTailEffect(const sead::Vector3f& start, const sead::Vector3f& tail);

    /// Makes @a owner the actor the beam follows, sharing its collision group.
    void setOwnerAndCollisionGroup(ksys::act::Actor* owner);
    /// Makes @a source the actor the beam originates from, using the @a bone_name bone as its
    /// starting point.
    void setSourceActorAndBone(ksys::act::Actor* source, const sead::SafeString& bone_name);
    /// Like setSourceActorAndBone, but offsets the origin by @a offset.
    void setSourceActorBoneAndOffset(ksys::act::Actor* source, const sead::SafeString& bone_name,
                                     const sead::Vector3f& offset);

    /// Returns the beam level of the actor accessed by @a accessor.
    static s32 getBeamLevel(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Bit 0 is set by requestBeamCollisionGroupSyncMaybe and cleared once the handlers have been
    /// applied in calcMaybe.
    enum class Flag : u32 {
        CollisionGroupSyncRequest = 1 << 0,
    };

    ksys::act::BaseProcLink& getSourceLink() { return mSourceLink; }
    const ksys::act::BaseProcLink& getSourceLink() const { return mSourceLink; }

    f32 getBeamLength() const { return mBeamLength; }

    const sead::Vector3f& getTailPos() const { return mTailPos; }

protected:
    /* 0xb90 */ sead::CriticalSection mSourceLock;
    /* 0xbd0 */ ksys::act::BaseProcLink mSourceLink;
    /* 0xbe0 */ gsys::BoneAccessKeyEx mSourceBoneHandle;
    /* 0xc18 */ sead::Vector3f mSourceOffset = sead::Vector3f::zero;
    /* 0xc24 */ f32 mBeamLength = 3.4028235e+38f;
    /* 0xc28 */ ksys::act::BaseProcLink mOwnerLink;
    /* 0xc38 */ ksys::act::BaseProcLink mAttackerLink;
    /* 0xc48 */ xlink2::HandleELink mTailEffectHandle;
    /* 0xc58 */ xlink2::HandleSLink mTailSoundHandle;
    /* 0xc68 */ sead::Vector3f mTailPos = sead::Vector3f::zero;
    /* 0xc78 */ aal::ShapeSegment* mTailShape = nullptr;
    /* 0xc80 */ f32 mTailScale = 1.0f;
    /* 0xc84 */ sead::Atomic<u32> mFlags;
};
KSYS_CHECK_SIZE_NX150(BeamBase, 0xc88);

/// Sets the length of the beam actor accessed by @a accessor.
/// The body (0x7100003b1c) has not been decompiled yet; only its signature is known.
void setBeamLength(f32 length, const ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
