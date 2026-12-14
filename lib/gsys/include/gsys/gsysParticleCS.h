#pragma once

#include <basis/seadTypes.h>

namespace agl {
class DrawContext;
}

namespace gsys {

class ParticleDrawArg;
class ParticleMgr;

/// The compute-shader part of the particle renderer: it prepares and releases the off-screen
/// render targets that the water and metaball effects are computed into.
class ParticleCS {
public:
    static void prepareWater(agl::DrawContext* context, ParticleMgr* mgr, ParticleDrawArg* arg,
                             const s32* list, s32 count);
    static void disorganizeWater(ParticleMgr* mgr, ParticleDrawArg* arg);
    static void disorganizeMetaball(ParticleMgr* mgr, ParticleDrawArg* arg);
};

}  // namespace gsys
