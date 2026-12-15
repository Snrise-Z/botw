#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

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
class ParticleMgr {
    SEAD_SINGLETON_DISPOSER(ParticleMgr)

public:
    ParticleMgr();
    // ParticleMgr actually derives from sead::ptcl::IPtclModelEnumerator, which is not modelled in
    // this repository yet; the virtual destructor is declared here so that the singleton disposer
    // calls it through the vtable like the original does.
    virtual ~ParticleMgr();

    nn::vfx::System* getNnVfxSystem() const { return mPtclSystem; }

    /// True if the given particle groups have to be drawn for the given pass mask.
    bool isNeedDraw(const s32* groups, s32 count, u32 mask) const;
    /// Draws the given particle groups.
    void drawList(agl::DrawContext* draw_context, const s32* groups, s32 count, u32 mask,
                  const ParticleDrawArg* arg, bool param) const;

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
