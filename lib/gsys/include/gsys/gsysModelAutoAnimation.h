#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <prim/seadTypedBitFlag.h>

#include <nn/g3d/g3d_AnimObj.h>
#include <nn/g3d/g3d_ResBoneVisibilityAnimData.h>
#include <nn/g3d/g3d_ResMaterialAnimData.h>
#include <nn/g3d/g3d_ResModelData.h>
#include <nn/g3d/g3d_ResSkeletalAnimData.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResFile;
class ResModel;
class ResSkeletalAnim;
class ResMaterialAnim;
class ResBoneVisibilityAnim;
class SkeletalAnimObj;
}  // namespace nn::g3d

namespace gsys {

class ModelNW;

/// Picks the animations of a model resource that the game plays back automatically.
class ModelAutoAnimation : public sead::hostio::Node {
public:
    ModelAutoAnimation();
    virtual ~ModelAutoAnimation();

    struct InitArg {
        InitArg();

        /// Searches the animations of a resource file for the automatic and random animations
        /// that match the model's name and registers them.
        void setResource(nn::g3d::ResFile* file, nn::g3d::ResModel* model);

        sead::FixedPtrArray<nn::g3d::ResSkeletalAnim, 32> mSkeletalAnims;       // 0x000
        sead::FixedPtrArray<nn::g3d::ResMaterialAnim, 32> mMaterialAnims;       // 0x110
        sead::FixedPtrArray<nn::g3d::ResBoneVisibilityAnim, 32> mBoneVisAnims;  // 0x220
        bool mIsRandomAnm[128];                                                 // 0x330
        s32 mNumAnims;                                                          // 0x3b0
    };
    KSYS_CHECK_SIZE_NX150(InitArg, 0x3b8);

    void setSpeed(f32 speed) { mSpeed = speed; }
    void forceUpdate();
    void forceFrame(f32 frame);
    void copyFrameTo(ModelAutoAnimation* dest) const;

private:
    friend class ModelNW;

    enum class Flag {
        PauseSkeletal = 1 << 1,
        PauseMaterial = 1 << 2,
        Enable = 1 << 3,
    };

    void initialize_(const InitArg& arg, ModelNW* model, sead::Heap* heap);
    void update_(ModelNW* model, f32 dt);

    ModelNW* mModel;                                          // 0x08
    sead::PtrArray<nn::g3d::SkeletalAnimObj> mSkeletalAnims;  // 0x10
    sead::PtrArray<nn::g3d::AnimObj> mAnims;                  // 0x20
    f32 mSpeed;                                               // 0x30
    sead::TypedBitFlag<Flag, u8> mFlags;                      // 0x34
};
KSYS_CHECK_SIZE_NX150(ModelAutoAnimation, 0x38);

}  // namespace gsys
