#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_GpuAddress.h>

#include <cstddef>

#include "KingSystem/Utils/Types.h"

namespace gsys {

/// A view of `nn::vfx::DrawParameterArg`, the parameter the particle system draws the emitters of
/// a core with. The particle manager fills the parameter of a core from its render state before it
/// draws an emitter of that core.
struct ParticleEmitterDrawParameter {
    u8 _0[0x10];
    /// The mask of the views the emitter is drawn for.
    u32 mViewMask;  // 0x10
    /// The shader type the emitter is drawn with; it is a ParticleShaderType value.
    s32 mShaderType;  // 0x14
    /// The descriptor slots of the two particle textures of the emitter.
    u64 mTexture0;  // 0x18
    u64 mTexture1;  // 0x20
    /// The emitter constant buffer of the core the emitter is drawn on, if the core has not bound
    /// one yet.
    const nn::gfx::GpuAddress* mEmitterConstantBuffer;  // 0x28
    u8 _30[0x40 - 0x30];
};
KSYS_CHECK_SIZE_NX150(ParticleEmitterDrawParameter, 0x40);

static_assert(offsetof(ParticleEmitterDrawParameter, mViewMask) == 0x10,
              "ParticleEmitterDrawParameter view mask offset mismatch");
static_assert(offsetof(ParticleEmitterDrawParameter, mShaderType) == 0x14,
              "ParticleEmitterDrawParameter shader type offset mismatch");
static_assert(offsetof(ParticleEmitterDrawParameter, mTexture0) == 0x18,
              "ParticleEmitterDrawParameter texture offset mismatch");
static_assert(offsetof(ParticleEmitterDrawParameter, mTexture1) == 0x20,
              "ParticleEmitterDrawParameter texture offset mismatch");
static_assert(offsetof(ParticleEmitterDrawParameter, mEmitterConstantBuffer) == 0x28,
              "ParticleEmitterDrawParameter emitter constant buffer offset mismatch");

}  // namespace gsys
