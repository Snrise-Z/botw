#pragma once

#include <basis/seadTypes.h>

namespace nn::g3d {

class ResVertex;

/// Partial model of a g3d shape resource's data block. Only the member the decompiled code reads
/// is named here.
struct ResShapeData {
    u8 _00[0x18];
    /// The vertex resource the shape draws its meshes with.
    const ResVertex* mResVertex;  // 0x18
};

}  // namespace nn::g3d
