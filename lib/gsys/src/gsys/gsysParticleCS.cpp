#include "gsys/gsysParticleCS.h"

#include <utility/aglDynamicTextureAllocator.h>

#include "gsys/gsysParticleDrawArg.h"
#include "gsys/gsysParticleMgr.h"

namespace gsys {

void ParticleCS::disorganizeWater(ParticleMgr* mgr, ParticleDrawArg* arg) {
    if (!mgr->mFlags.isOn(ParticleMgr::Flag::WaterCS))
        return;

    agl::utl::DynamicTextureAllocator::instance()->free(arg->mWaterTexture);
}

void ParticleCS::disorganizeMetaball(ParticleMgr* mgr, ParticleDrawArg* arg) {
    if (!mgr->mFlags.isOn(ParticleMgr::Flag::MetaballCS))
        return;

    agl::utl::DynamicTextureAllocator* allocator = agl::utl::DynamicTextureAllocator::instance();
    if (arg->mMetaballTextureA != nullptr) {
        allocator->free(arg->mMetaballTextureA);
        arg->mMetaballTextureA = nullptr;
    }

    if (arg->mMetaballTextureB != nullptr) {
        allocator->free(arg->mMetaballTextureB);
        arg->mMetaballTextureB = nullptr;
    }
}

}  // namespace gsys
