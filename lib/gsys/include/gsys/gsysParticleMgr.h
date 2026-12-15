#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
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

    /// True if the given particle groups have to be drawn for the given pass mask.
    bool isNeedDraw(const s32* groups, s32 count, u32 mask) const;
    /// Draws the given particle groups.
    void drawList(agl::DrawContext* draw_context, const s32* groups, s32 count, u32 mask,
                  const ParticleDrawArg* arg, bool param) const;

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
    /* 0xd7d0 */ u8 _d7d0;
    /// Enables the compute-shader effects: bit 0 is water, bit 2 is the metaball.
    /* 0xd7d1 */ u8 mCsFlags;
    /* 0xd7d2 */ u8 _d7d2[0xd840 - 0xd7d2];
};

}  // namespace gsys
