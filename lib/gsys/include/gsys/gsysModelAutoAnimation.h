#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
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

/// Picks the animations of a model resource that the game plays back automatically.
class ModelAutoAnimation {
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
};

}  // namespace gsys
