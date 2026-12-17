#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::util::neon {
struct MatrixRowMajor4x4fType;
}

namespace nn::g3d {

/// View of the members that gsys reads from an nn::g3d::SkeletonObj. The NintendoWare header only
/// models the resource pointer of the object, so the flags and the world matrices are read through
/// this view.
struct SkeletonObjView {
    /// Set when a shape calculates its bounds from the skeleton's matrices.
    static constexpr u16 cFlagShapeBoundUpdated = 8;

    u8 _00[0x08];  // 0x00
    /// Holds cFlagShapeBoundUpdated while the bounds of the shapes are calculated.
    u16 mFlags;           // 0x08
    u8 _0a[0x20 - 0x0a];  // 0x0a
    /// The world matrix of every bone of the skeleton.
    nn::util::neon::MatrixRowMajor4x4fType* mWorldMtxArray;  // 0x20
};
KSYS_CHECK_SIZE_NX150(SkeletonObjView, 0x28);

}  // namespace nn::g3d
