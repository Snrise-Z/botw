#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <cstddef>

#include "gsys/gsysParticleSystemCoreState.h"

namespace gsys {

/// A view of `nn::vfx::System` that exposes the per-core render state buffer and the model scene
/// emitter set at their real offsets.
struct ParticleSystemLayout {
    u8 _0[0x08];
    sead::Buffer<ParticleSystemCoreState> mCoreStates;  // 0x008
    u8 _18[0x18a0 - 0x18];
    /// The emitter set of the particles of the model scene. The particle system only has one when
    /// it has the heaps for the model scene, and particle group 0x3f is not calculated without
    /// it.
    void* mModelEmitterSet;  // 0x18a0
    u8 _18a8[0x294c - 0x18a8];
    /// Whether the particles of the model scene are calculated with a zero scale and the
    /// previous buffer.
    bool mFreezeModelEmitterSet;  // 0x294c
};

static_assert(offsetof(ParticleSystemLayout, mCoreStates) == 0x008,
              "ParticleSystemLayout core state buffer offset mismatch");
static_assert(offsetof(ParticleSystemLayout, mModelEmitterSet) == 0x18a0,
              "ParticleSystemLayout model emitter set offset mismatch");
static_assert(offsetof(ParticleSystemLayout, mFreezeModelEmitterSet) == 0x294c,
              "ParticleSystemLayout freeze offset mismatch");

}  // namespace gsys
