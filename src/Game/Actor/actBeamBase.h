#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "gsys/gsysModelAccessKey.h"

namespace aal {
class ShapeSegment;
}  // namespace aal

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::act {

/// Beam actor base class.
class BeamBase : public DynamicActor {
    SEAD_RTTI_OVERRIDE(BeamBase, DynamicActor)
public:
    explicit BeamBase(const CreateArg& arg);
    ~BeamBase() override;

    /// Returns the beam level of the actor accessed by @a accessor.
    static s32 getBeamLevel(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Makes @a owner the actor the beam follows, sharing its collision group.
    void setOwnerAndCollisionGroup(ksys::act::Actor* owner);

    /// Makes @a source the actor the beam originates from, using the @a bone_name bone as its
    /// starting point.
    void setSourceActorAndBone(ksys::act::Actor* source, const sead::SafeString& bone_name);

    bool shouldUnload(u32* out_reason) override;
    void onEnterDelete_() override;
    void onEnterSleep_() override;
    bool prepareInit_(sead::Heap* heap, PrepareArg& arg) override;
    void onPreDeleteStart_(PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    ksys::act::Actor* getAttackerActor() override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    void updateMtxFromPhysics() override;

    /// Updates the beam's transform and physics bodies from the source actor.
    virtual void updateFromSource();
    /// Moves the beam's tail to @a pos.
    virtual void setTailPos(const sead::Vector3f& pos);
    /// Writes the beam's start position to @a out.
    virtual void getStartPos(sead::Vector3f* out);
    /// Resets the beam's current length.
    virtual void resetLength();

    /// Calculates the matrix of the source actor/bone. Returns whether it succeeded.
    bool calcStartMtxFromSource(sead::Matrix34f* out);
    void updateStartPosFromSource();
    void updateEffectFromStartPosMaybe();
    void emitTailEffects();
    void fadeLinks();
    void updateTailEffect(const sead::Vector3f& pos, const sead::Vector3f& arg);
    void setSourceActorBoneAndOffset(ksys::act::Actor* source, const sead::SafeString& bone_name,
                                     const sead::Vector3f& offset);

    /* 0xb90 */ sead::CriticalSection mCS;
    /* 0xbd0 */ ksys::act::BaseProcLink mSourceActorLink;
    /* 0xbe0 */ gsys::BoneAccessKeyEx mBoneAccess;
    /* 0xc18 */ sead::Vector3f mSourceOffset;
    /* 0xc24 */ f32 mMaxLength = 3.4028235e38f;
    /* 0xc28 */ ksys::act::BaseProcLink mOwnerActorLink;
    /* 0xc38 */ ksys::act::BaseProcLink mAttackerActorLink;
    /* 0xc48 */ xlink2::HandleELink mTailEffect;
    /* 0xc58 */ xlink2::HandleSLink mTailSound;
    /* 0xc68 */ sead::Vector3f mTailPos;
    /* 0xc78 */ aal::ShapeSegment* mShape = nullptr;
    /* 0xc80 */ f32 mLengthScale = 1.0f;
    /* 0xc84 */ sead::Atomic<u32> mFlags{};
};
KSYS_CHECK_SIZE_NX150(BeamBase, 0xc88);

/// Sets the length of the beam actor accessed by @a accessor.
/// The body (0x7100003b1c) has not been decompiled yet; only its signature is known.
void setBeamLength(f32 length, const ksys::act::ActorLinkConstDataAccess& accessor);

}  // namespace uking::act
