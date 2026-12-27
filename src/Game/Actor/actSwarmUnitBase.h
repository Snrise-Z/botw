#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Resource/resModelTextureBinding.h"
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/System/VFRValue.h"
#include "KingSystem/Utils/Types.h"

namespace gsys {
class Model;
class ModelAnimation;
}  // namespace gsys

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// A single unit (one sub-model) of a swarm.
class SwarmUnitBase {
    SEAD_RTTI_BASE(SwarmUnitBase)
public:
    SwarmUnitBase();
    virtual ~SwarmUnitBase();

    virtual bool initModel(ksys::act::Actor* actor, sead::Heap* heap);
    virtual void finalizeModel();
    virtual void reset();
    virtual void calc();
    virtual void applyVelocity();
    virtual bool requestModelDelete();
    /// Removes the unit from the swarm's active count without destroying its model.
    virtual void release();

    bool isReleased() const { return mFlags.isOnBit(0); }
    bool isHidden() const { return mFlags.isOnBit(1); }
    bool isShrinking() const { return mFlags.isOnBit(3); }
    void applyModelOpacity(f32 opacity);
    void startFadeIn();
    void startFadeOut();

    void setRotation(const sead::Matrix33f& rotation);
    void setTranslationFromLocal(const sead::Vector3f& pos);
    void getLocalPos(sead::Vector3f* pos) const;

    bool allocateAndLoadModelResources(sead::Heap* heap);

    /// Returns true if a new material animation was applied to this unit.
    bool setMaterialAnim(f32 frame, const sead::SafeString& name);

    /// Creates the model animation that plays the sub-models' animations. When @a flag is set the
    /// animation resources are loaded from the actor's AddRes list; otherwise the model resources
    /// that have already been loaded are reused. Returns whether the animation was created.
    bool createAnimation(sead::Heap* heap, bool flag);

    /// The unit's transform; its translation is in world space, unlike mPatternPos.
    /* 0x08 */ sead::Matrix34f mLocalMtx = sead::Matrix34f::ident;
    /// The mean velocity advances the unit and is inherited by its drop actor.
    /* 0x38 */ ksys::VFRVec3f mVelocity{sead::Vector3f::zero};
    /// How fast the unit follows its target, as a lerp factor.
    /* 0x5c */ f32 mSubAccRate = 0.1f;
    /// Position in the formation and the displaced target used during damage reactions.
    /* 0x60 */ sead::Vector3f mPatternPos = sead::Vector3f::zero;
    /* 0x6c */ sead::Vector3f mNoisedPos;
    /// The model the unit drives.
    /* 0x78 */ gsys::Model* mModel = nullptr;
    /// The number of loaded entries of mModelResources.
    /* 0x80 */ s32 mNumModelResources = 0;
    /// The model resources the unit has loaded, one per sub-model.
    /* 0x88 */ sead::Buffer<ksys::res::ResDerived> mModelResources;
    /// Texture bindings that tie the loaded model resources' textures together.
    /* 0x98 */ sead::Buffer<ksys::res::ModelTextureBinding> mTextureBindings;
    /// The animation that plays the sub-models' animations, created from mModelResources.
    /* 0xa8 */ gsys::ModelAnimation* mAnimation = nullptr;
    /// The actor whose sub-models the unit drives.
    /* 0xb0 */ ksys::act::Actor* mActor = nullptr;
    /* 0xb8 */ sead::BitFlag16 mFlags{};
    /// Multiplied by the swarm's scale when applying the unit transform to its model.
    /* 0xbc */ f32 mScale = 1.0f;
    /// Gull movement schedules the next cry independently for every bird.
    /* 0xc0 */ xlink2::HandleSLink mCrySound;
    /* 0xd0 */ f32 mCryTimer{};
};
KSYS_CHECK_SIZE_NX150(SwarmUnitBase, 0xd8);

}  // namespace uking::act
