#pragma once

#include <basis/seadTypes.h>
#include <nn/vfx/vfx_Types.h>

#include <cstddef>

namespace gsys {

/// A view of `nn::vfx::DrawEmitterProfilerArg`, the argument the particle system passes to the
/// callback that draws an emitter of a particle draw list.
struct ParticleEmitterProfilerArg {
    u8 _0[0x08];
    /// The particle system the emitter is drawn with.
    nn::vfx::System* mSystem;  // 0x08
    u8 _10[0x08];
    /// The emitter that is drawn.
    nn::vfx::Emitter* mEmitter;  // 0x18
    u8 _20[0x08];
    /// The pointer the particle draw list passed to DrawSortBuffer, here the draw argument.
    void* mUserData;  // 0x28
};

static_assert(offsetof(ParticleEmitterProfilerArg, mSystem) == 0x08,
              "ParticleEmitterProfilerArg system offset mismatch");
static_assert(offsetof(ParticleEmitterProfilerArg, mEmitter) == 0x18,
              "ParticleEmitterProfilerArg emitter offset mismatch");
static_assert(offsetof(ParticleEmitterProfilerArg, mUserData) == 0x28,
              "ParticleEmitterProfilerArg user data offset mismatch");

}  // namespace gsys
