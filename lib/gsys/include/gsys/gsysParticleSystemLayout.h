#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <cstddef>
#include <nn/vfx/vfx_Types.h>

#include "gsys/gsysParticleEmitterDrawParameter.h"
#include "gsys/gsysParticleSystemCoreState.h"

namespace gsys {

/// A view of `nn::vfx::System` that exposes the per-core render state buffer and the model scene
/// emitter set at their real offsets.
struct ParticleSystemLayout {
    u8 _0[0x08];
    sead::Buffer<ParticleSystemCoreState> mCoreStates;  // 0x008
    u8 _18[0x20 - 0x18];                                // 0x018
    /// The draw parameters the particle system draws the emitters of the cores with.
    ParticleEmitterDrawParameter* mCoreDrawParameters;  // 0x020
    u8 _28[0x11e0 - 0x28];
    /// The callback the particle system calls for every emitter it draws; the particle manager
    /// sets it while a particle draw list is drawn.
    void (*mDrawEmitterProfilerCallback)(nn::vfx::DrawEmitterProfilerArg&);  // 0x11e0
    u8 _11e8[0x18a0 - 0x11e8];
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
static_assert(offsetof(ParticleSystemLayout, mCoreDrawParameters) == 0x020,
              "ParticleSystemLayout core draw parameters offset mismatch");
static_assert(offsetof(ParticleSystemLayout, mDrawEmitterProfilerCallback) == 0x11e0,
              "ParticleSystemLayout draw emitter profiler callback offset mismatch");
static_assert(offsetof(ParticleSystemLayout, mModelEmitterSet) == 0x18a0,
              "ParticleSystemLayout model emitter set offset mismatch");
static_assert(offsetof(ParticleSystemLayout, mFreezeModelEmitterSet) == 0x294c,
              "ParticleSystemLayout freeze offset mismatch");

}  // namespace gsys
