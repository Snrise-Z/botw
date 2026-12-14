#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>

namespace nn::vfx {
class System;
}

namespace gsys {

class ParticleCS;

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

    nn::vfx::System* getNnVfxSystem() const { return mNnVfxSystem; }

private:
    friend class ParticleCS;

    /* 0x0028 */ nn::vfx::System* mNnVfxSystem;
    /* 0x0030 */ u8 _30[0xd7d0 - 0x30];
    /* 0xd7d0 */ u8 _d7d0;
    /// Enables the compute-shader effects: bit 0 is water, bit 2 is the metaball.
    /* 0xd7d1 */ u8 mCsFlags;
    /* 0xd7d2 */ u8 _d7d2[0xd840 - 0xd7d2];
};

}  // namespace gsys
