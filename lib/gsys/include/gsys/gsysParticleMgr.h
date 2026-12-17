#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <prim/seadTypedBitFlag.h>
#include <ptcl/seadIPtclModelEnumerator.h>

#include <ptcl/seadPtclSystem.h>

namespace agl {
class DrawContext;
}

namespace gsys {

class ParticleCS;
class ParticleDrawArg;

/// Manages the particles of every effect in the game.
///
/// Only the members used by the effect resource manager are modelled so far; the rest of the class
/// is not decompiled yet.
class ParticleMgr : public sead::ptcl::IPtclModelEnumerator {
    SEAD_SINGLETON_DISPOSER(ParticleMgr)

public:
    ParticleMgr();
    virtual ~ParticleMgr();

    nn::vfx::System* getNnVfxSystem() const { return mPtclSystem; }

    /// Binds the particle system's custom shader textures to the draw context of the argument;
    /// installed by the effect system.
    using SetTexturesCallback = void (*)(nn::vfx::System*, const ParticleDrawArg*);

    /// True if the given particle groups have to be drawn for the given pass mask.
    bool isNeedDraw(const s32* groups, s32 count, u32 mask) const;
    /// Draws the given particle groups.
    void drawList(agl::DrawContext* draw_context, const s32* groups, s32 count, u32 mask,
                  const ParticleDrawArg* arg, bool param) const;
    /// Draws the particles of the argument with the compute-shader emitter of the batch
    /// calculation.
    void BatchCalculationStreamOutEmitter(agl::DrawContext* draw_context,
                                          const ParticleDrawArg* arg, u32 mask);

    /// The render flags of the particle system.
    enum class Flag : u32 {
        /// The water effect is rendered with a compute shader.
        WaterCS = 1 << 8,
        /// The metaball effect is rendered with a compute shader.
        MetaballCS = 1 << 10,
        /// The particle draw argument takes its textures from the per-pass screen buffer data.
        PerPassTextures = 1 << 16,
        /// The alpha-tested particle shader is replaced by the normal one.
        NoAlphaTestShader = 1 << 20,
    };

    u32 getNumModel() override;
    sead::SafeString getModelName(s32) override;
    u32 getNumBone(const sead::SafeString&) override;
    sead::SafeString getBoneName(const sead::SafeString&, s32) override;
    void getBoneMtx(sead::Matrix34f*, const sead::SafeString&, s32) override;
    void getModelRootMtx(sead::Matrix34f*, const sead::SafeString&) override;

private:
    friend class ParticleCS;
    friend class ModelSceneContext;

    /* 0x0028 */ sead::ptcl::PtclSystem* mPtclSystem;
    /* 0x0030 */ u8 _30[0xd7d0 - 0x30];
    /* 0xd7d0 */ sead::TypedBitFlag<Flag, u32> mFlags;
    /* 0xd7d4 */ u8 _d7d4[0xd830 - 0xd7d4];
    /* 0xd830 */ SetTexturesCallback mSetTexturesCallback;
    /* 0xd838 */ u8 _d838[0xd840 - 0xd838];
};

}  // namespace gsys
