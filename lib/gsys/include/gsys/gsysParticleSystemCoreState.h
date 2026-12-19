#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_GpuAddress.h>

#include <cstddef>

namespace gsys {

/// The texture slots a custom shader samples a custom shader texture through, for one custom
/// shader texture type and one shader stage.
struct CustomShaderTextureSlot {
    /// The slot the pixel shader samples the texture through, or -1 when the stage does not sample
    /// it.
    s32 mPixelSlot;  // 0x00
    /// The slot the vertex shader samples the texture through, or -1 when the stage does not
    /// sample it.
    s32 mVertexSlot;  // 0x04
};

/// The custom shader texture slots of a shader of the VFX library. The library fills the slots of
/// every custom shader texture type when it builds the shader; the game reads them when it binds a
/// custom shader texture.
struct CustomShaderTextureSlotTable {
    u8 _00[0x14];  // 0x00
    /// The slots of every custom shader texture type, indexed by that type.
    CustomShaderTextureSlot mSlots[1];  // 0x14
};

/// The render state of one core of the particle system that the particle draw argument reads.
///
/// The SDK's `nn::vfx::System` is only an opaque byte buffer in this tree, so this view exposes
/// the small part of the per-core buffer that the game accesses, with its real offsets.
struct ParticleSystemCoreState {
    /// The state of one particle group of the core. The particle system accumulates the flags of
    /// the emitter sets that belong to the group in the first word of the entry.
    union GroupState {
        /// The flags of the emitter sets of the group.
        u32 mEmitterSetFlags;  // 0x600 + 4 * group
        /// The same flags, byte by byte.
        struct {
            u8 mEmitterSetFlagsLow;   // 0x600
            u8 mEmitterSetFlagsHigh;  // 0x601
            u8 _2[2];                 // 0x602
        } mBytes;
    };

    /// The view mask of the core, built by ParticleMgr::drawList as `1 << draw_arg->mViewIndex`.
    u32 mViewMask;  // 0x000

    u8 _004[4];  // 0x004

    /// The particle passes each group has particles for, as a bit set; a pass bit is
    /// `1 << ParticlePass`. ParticleMgr::isNeedDraw tests it per core.
    u32 mGroupPassMask[0x40];  // 0x008

    /// The shader type the particle draw lists of the core are drawn with; it is a
    /// ParticleShaderType value and is only set while a draw list is drawn.
    s32 mShaderType;  // 0x108

    u8 _10c[0x5e0 - 0x10c];

    /// The constant buffer address the particle system draws the emitters of the core with.
    nn::gfx::GpuAddress mEmitterConstantBufferAddress;  // 0x5e0

    /// The texture ids the system reads the particle textures with, or -1 when no texture is
    /// registered for the slot.
    u64 mTexture0;  // 0x5f0
    u64 mTexture1;  // 0x5f8

    /// The state of every particle group of the core.
    GroupState mGroupStates[0x40];  // 0x600

    u8 _700[0x800 - 0x700];  // 0x700

    /// The custom shader texture slots of the shader the core currently draws an emitter with, or
    /// null while no emitter is drawn.
    CustomShaderTextureSlotTable* mCustomShaderTextureSlots;  // 0x800

    u8 _808[0x828 - 0x808];  // 0x808

    /// Whether the emitter constant buffer of the core has already been bound; the draw parameter
    /// of the core only passes the address of the buffer on when it has not.
    bool mEmitterConstantBufferBound;  // 0x828

    u8 _829[0x830 - 0x829];
};

static_assert(offsetof(ParticleSystemCoreState, mGroupPassMask) == 0x008,
              "ParticleSystemCoreState group pass mask offset mismatch");
static_assert(offsetof(ParticleSystemCoreState, mShaderType) == 0x108,
              "ParticleSystemCoreState shader type offset mismatch");
static_assert(offsetof(ParticleSystemCoreState, mEmitterConstantBufferAddress) == 0x5e0,
              "ParticleSystemCoreState emitter constant buffer offset mismatch");
static_assert(offsetof(ParticleSystemCoreState, mCustomShaderTextureSlots) == 0x800,
              "ParticleSystemCoreState custom shader texture slots offset mismatch");
static_assert(offsetof(ParticleSystemCoreState, mEmitterConstantBufferBound) == 0x828,
              "ParticleSystemCoreState emitter constant buffer flag offset mismatch");
static_assert(sizeof(ParticleSystemCoreState) == 0x830, "ParticleSystemCoreState size mismatch");

}  // namespace gsys
