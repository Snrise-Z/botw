#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <cstddef>
#include <nn/vfx/vfx_Types.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysParticleSystemCoreState.h"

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
