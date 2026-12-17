#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

class Bounding;

/// View of the fields that gsys reads from an nn::g3d::ResShape and that the NintendoWare header
/// leaves unnamed.
struct ResShapeView {
    /// The block of a shape that its vertex data is stored in; only the vertex count is modelled.
    struct VertexBlock {
        u8 _00[0x58];      // 0x00
        s32 mVertexCount;  // 0x58
    };

    u8 _00[0x18];  // 0x00
    /// The block that the shape's vertex data is stored in.
    const VertexBlock* mVertexBlock;  // 0x18
    u8 _20[0x08];                     // 0x20
    /// The bones whose matrices the bounds of a shape without vertex data are transformed by.
    const u16* mBoundBoneIndices;  // 0x28
    u8 _30[0x10];                  // 0x30
    /// The bounding volume of every LOD level and sub mesh of the shape.
    const Bounding* mBoundings;  // 0x40
    u8 _48[0x18];                // 0x48
    /// The matrix of the skeleton that the bounds of a shape without vertex skinning follow.
    u16 mBoundMtxIndex;  // 0x60
    u8 _62[0x02];        // 0x62
    /// The number of entries in mBoundBoneIndices.
    u16 mBoundBoneNum;  // 0x64
    u8 _66[0x2];        // 0x66
};
KSYS_CHECK_SIZE_NX150(ResShapeView, 0x68);

}  // namespace nn::g3d
