#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>

#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {
class ResFile;
class ResModel;
class ResSkeletalAnim;
class ResMaterialAnim;
class ResBoneVisibilityAnim;

// Partial models of the resource data blocks. Only the fields used by gsys are declared; the
// name of every resource is stored as a two-byte-length-prefixed string so it is modelled with
// nn::util::BinPtrToString.

struct ResModelData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x58];
};
KSYS_CHECK_SIZE_NX150(ResModelData, 0x70);

struct ResSkeletalAnimData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x48];
};
KSYS_CHECK_SIZE_NX150(ResSkeletalAnimData, 0x60);

struct ResMaterialAnimData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x60];
};
KSYS_CHECK_SIZE_NX150(ResMaterialAnimData, 0x78);

struct ResBoneVisibilityAnimData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;  // 0x10
    u8 _18[0x50];
};
KSYS_CHECK_SIZE_NX150(ResBoneVisibilityAnimData, 0x68);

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
