#pragma once

#include <basis/seadTypes.h>
#include <cstddef>

namespace gsys {

/// A view of `sead::ptcl::PtclSystem` that exposes the members the particle manager reads beyond
/// the parts its header models.
struct ParticleSystemStateLayout {
    u8 _0[0x18a0];
    /// The emitter set of the particles of the model scene. The particle system only has one when
    /// it has the heaps for the model scene, and particle group 0x3f is not calculated without
    /// it.
    void* mModelEmitterSet;  // 0x18a0
    u8 _18a8[0x294c - 0x18a8];
    /// Whether the particles of the model scene are calculated with a zero scale and the
    /// previous buffer.
    bool mFreezeModelEmitterSet;  // 0x294c
};

static_assert(offsetof(ParticleSystemStateLayout, mModelEmitterSet) == 0x18a0,
              "ParticleSystemStateLayout model emitter set offset mismatch");
static_assert(offsetof(ParticleSystemStateLayout, mFreezeModelEmitterSet) == 0x294c,
              "ParticleSystemStateLayout freeze offset mismatch");

}  // namespace gsys
