#pragma once

#include <basis/seadTypes.h>

#include "gsys/gsysAnimationAccessKey.h"
#include "gsys/gsysG3dResAnimationEx.h"
#include "gsys/gsysSkeletalAnmType.h"

#include <nn/g3d/g3d_ICalculateBlendWeightCallback.h>

namespace nn::g3d {
class AnimObj;
class SkeletalAnimBlender;
class SkeletalAnimObj;
}  // namespace nn::g3d

namespace gsys {

class ModelAnimation;
class ModelNW;

/// Interface of the object that gsys::ModelAnimation notifies while it applies the skeletal and
/// material animations of a model (ModelAnimation::mCallback). ASList implements it to hand the
/// blend weights of the actor's partial animations to the model animation.
class IModelAnimationCallback {
public:
    /// Called by ModelAnimation::applySkeletalAnmImpl_() right after the skeletal animation of
    /// one slot, @a anim_obj, has been calculated and applied to @a model.
    virtual void onSkeletalAnmApplied(ModelAnimation* animation, ModelNW* model,
                                      AnimationAccessKey<SkeletalAnmType> key,
                                      nn::g3d::SkeletalAnimObj* anim_obj) = 0;

    /// Called by ModelAnimation::applySkeletalAnmImpl_() right after @a blender has blended the
    /// skeletal animations of @a model.
    virtual void onSkeletalAnmBlended(ModelAnimation* animation, ModelNW* model,
                                      nn::g3d::SkeletalAnimBlender* blender) = 0;

    /// Called by ModelAnimation::Exec() while the skeletal animation of the slot
    /// @a skeletal_anm_index is blended with a partial animation, so that the callback can add the
    /// weights of the animation's bones in @a arg.
    virtual void
    calculateBlendBoneWeight(ModelAnimation* animation, ModelNW* model, u16 skeletal_anm_index,
                             nn::g3d::ICalculateBlendWeightCallback::CallbackArg& arg) = 0;

    /// Called by ModelAnimation::applyMaterialAnm() right after the material animation of @a key,
    /// @a anim_obj, has been applied to @a model.
    virtual void onMaterialAnmApplied(ModelAnimation* animation,
                                      AnimationAccessKey<MaterialAnmType> key, s32 index,
                                      nn::g3d::AnimObj* anim_obj) = 0;

    /// Called by ModelAnimation::applyMaterialAnm() instead of onMaterialAnmApplied() for the
    /// MaterialAnmType::Fvb material animations.
    virtual void onFvbAnmApplied(ModelAnimation* animation, AnimationAccessKey<MaterialAnmType> key,
                                 s32 index, nn::g3d::AnimObj* anim_obj) = 0;
};

}  // namespace gsys
