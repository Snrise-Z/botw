#pragma once

#include <basis/seadTypes.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"
#include "nn/g3d/ResMaterialData.h"
#include "nn/g3d/ResShape.h"
#include "nn/g3d/SkeletonData.h"

namespace nn::g3d {

/// Partial model of a g3d model resource's data block. Only the fields used by gsys are declared;
/// the name is stored as a two-byte-length-prefixed string. The block is 0x78 bytes long, which is
/// also the stride of the model array in a resource file.
struct ResModelData {
    u8 _0[0x10];
    nn::util::BinPtrToString mName;        // 0x10
    u8 _18[0x8];                           // 0x18
    nn::g3d::SkeletonData* mSkeleton;      // 0x20
    u8 _28[0x8];                           // 0x28
    nn::g3d::ResShape* mShapes;            // 0x30
    u8 _38[0x8];                           // 0x38
    nn::g3d::ResMaterialData* mMaterials;  // 0x40
    u8 _48[0x18];                          // 0x48
    void* mEx;                             // 0x60: the gsys extension attached to this model
    u8 _68[0x2];                           // 0x68
    u16 mShapeCount;                       // 0x6a
    u16 mMaterialCount;                    // 0x6c
    u8 _6e[0xa];                           // 0x6e
};
KSYS_CHECK_SIZE_NX150(ResModelData, 0x78);

}  // namespace nn::g3d
