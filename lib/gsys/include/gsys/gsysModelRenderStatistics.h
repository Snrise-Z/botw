#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

/// Rendering statistics collected while a model is drawn.
///
/// The individual counters are still unknown (ModelRenderCache has not been decompiled yet), so
/// they are simply named after their likely meaning.
class ModelRenderStatistics {
public:
    u32 mNumRenderUnit;  // 0x00
    u32 mNumShape;       // 0x04
    u32 mNumDrawCall;    // 0x08
    u32 mNumPrimitive;   // 0x0c
    u32 mNumVisible;     // 0x10
    u32 mNumCulled;      // 0x14
    u32 mNumOccluded;    // 0x18
};
KSYS_CHECK_SIZE_NX150(ModelRenderStatistics, 0x1c);

}  // namespace gsys
