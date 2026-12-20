#pragma once

#include <basis/seadTypes.h>

#include <cstddef>

namespace gsys {

/// A temporary view of the model scene emitter set fields of `sead::ptcl::PtclSystem`, which the
/// sead header does not expose yet.
/// LIBRARY GAP: sead::ptcl::PtclSystem is missing the model scene emitter set pointer at 0x18a0
/// and its freeze flag at 0x294c.
struct ParticleSystemLayout {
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

static_assert(offsetof(ParticleSystemLayout, mModelEmitterSet) == 0x18a0,
              "ParticleSystemLayout model emitter set offset mismatch");
static_assert(offsetof(ParticleSystemLayout, mFreezeModelEmitterSet) == 0x294c,
              "ParticleSystemLayout freeze offset mismatch");

}  // namespace gsys
