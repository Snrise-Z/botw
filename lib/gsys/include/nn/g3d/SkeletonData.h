#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::util {
struct FloatColumnMajor4x3;
}

namespace nn::g3d {

/// Partial view of a g3d skeleton resource's data block, as laid out by BotW 1.5.0. The SDK's
/// nn::g3d::ResSkeletonData declares extra fields before the bone count, so gsys uses this view.
struct SkeletonData {
    u8 _00[0x20];  // 0x00
    /// The bone that each of the skeleton's matrices belongs to.
    const s16* mMtxToBoneTable;  // 0x20
    /// The inverse bind matrices of the skeleton's smooth matrices.
    const nn::util::FloatColumnMajor4x3* mInvModelMtxArray;  // 0x28
    u8 _30[0xc];                                             // 0x30
    u16 mBoneCount;                                          // 0x3c
    /// The number of matrices that are skinned by the vertices of the model.
    u16 mSmoothMtxCount;  // 0x3e
    /// The number of matrices that are bound to a single bone.
    u16 mRigidMtxCount;  // 0x40
    u8 _42[0x6];         // 0x42
};
KSYS_CHECK_SIZE_NX150(SkeletonData, 0x48);

}  // namespace nn::g3d
