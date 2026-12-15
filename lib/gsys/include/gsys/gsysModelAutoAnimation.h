#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include <nn/g3d/ResBoneVisibilityAnimData.h>
#include <nn/g3d/ResMaterialAnimData.h>
#include <nn/g3d/ResModelData.h>
#include <nn/g3d/ResSkeletalAnimData.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {
class ResFile;
class ResModel;
class ResSkeletalAnim;
class ResMaterialAnim;
class ResBoneVisibilityAnim;
}  // namespace nn::g3d

namespace gsys {

class ModelNW;

/// Picks the animations of a model resource that the game plays back automatically.
class ModelAutoAnimation : public sead::hostio::Node {
public:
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

    ModelAutoAnimation();
    virtual ~ModelAutoAnimation();

    bool initialize_(const InitArg& arg, ModelNW* model, sead::Heap* heap);
    void update_(ModelNW* model, float dt);
    void forceUpdate();
    void forceFrame(float frame);
    void copyFrameTo(ModelAutoAnimation* other) const;

    ModelNW* mOwner;  // 0x08
    u8 _10[0x28];     // 0x10
};
KSYS_CHECK_SIZE_NX150(ModelAutoAnimation, 0x38);

}  // namespace gsys
