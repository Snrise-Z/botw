#pragma once

#include <basis/seadTypes.h>

namespace gsys {

/// The render state of one core of the particle system that the particle draw argument reads.
///
/// The SDK's `nn::vfx::System` is only an opaque byte buffer in this tree, so this view exposes
/// the small part of the per-core buffer that the game accesses, with its real offsets.
struct ParticleSystemCoreState {
    /// The view mask of the core, built by ParticleMgr::drawList as `1 << draw_arg->mViewIndex`.
    u32 mViewMask;  // 0x000

    u8 _004[0x5f0 - 0x004];

    /// The texture ids the system reads the particle textures with, or -1 when no texture is
    /// registered for the slot.
    u64 mTexture0;  // 0x5f0
    u64 mTexture1;  // 0x5f8

    u8 _600[0x830 - 0x600];
};

static_assert(sizeof(ParticleSystemCoreState) == 0x830, "ParticleSystemCoreState size mismatch");

}  // namespace gsys
