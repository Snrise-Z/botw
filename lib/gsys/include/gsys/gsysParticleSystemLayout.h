#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>

#include "gsys/gsysParticleSystemCoreState.h"

namespace gsys {

/// A view of `nn::vfx::System` that exposes the per-core render state buffer at its real offset.
struct ParticleSystemLayout {
    u8 _0[0x08];
    sead::Buffer<ParticleSystemCoreState> mCoreStates;  // 0x008
};

static_assert(sizeof(ParticleSystemLayout) == 0x18, "ParticleSystemLayout size mismatch");

}  // namespace gsys
