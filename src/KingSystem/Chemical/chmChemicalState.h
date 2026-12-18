#pragma once

#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::chm {

/// The accumulated state of the element that is currently acting on a chemical object: where the
/// element effect was applied and how strong it is. The chemical simulation keeps exactly one of
/// these per object and zeroes it whenever the element is reset.
struct ChemicalState {
    u64 _0 = 0;         // 0x00
    u64 _8 = 0;         // 0x08
    u8 _10[0x60] = {};  // 0x10
    /// Where the element effect was applied to the object.
    sead::Vector3f mPosition = sead::Vector3f::zero;  // 0x70
    /// How strongly the element acts on the object; positive while it is active.
    f32 mLevel = 0.0f;  // 0x7c
};
KSYS_CHECK_SIZE_NX150(ChemicalState, 0x80);

}  // namespace ksys::chm
