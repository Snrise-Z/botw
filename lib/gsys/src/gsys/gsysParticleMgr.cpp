#include "gsys/gsysParticleMgr.h"

#include <common/aglDrawContext.h>

#include "gsys/gsysParticleDrawArg.h"

namespace gsys {

SEAD_SINGLETON_DISPOSER_IMPL(ParticleMgr)

void ParticleMgr::BatchCalculationStreamOutEmitter(agl::DrawContext* draw_context,
                                                   const ParticleDrawArg* arg, u32 mask) {
    // The argument is passed to the SDK emitter as opaque user data and the draw context is
    // stored on it before the particles are drawn, so its constness is not kept.
    ParticleDrawArg* const draw_arg = const_cast<ParticleDrawArg*>(arg);
    draw_arg->mDrawContext = draw_context;

    mPtclSystem->beginRender(draw_context->getCommandBuffer(), arg->mProjectionMatrix,
                             arg->mViewMatrix, arg->mCameraPosition, arg->mNear, arg->mFar,
                             arg->mFrustumFovy);
    draw_context->changeShaderMode(agl::cShaderMode_UniformBlock,
                                   static_cast<agl::ShaderOptimizeType>(1));

    if (mSetTexturesCallback != nullptr)
        mSetTexturesCallback(mPtclSystem, arg);

    mPtclSystem->BatchCalculationComputeShaderEmitter(draw_context->getCommandBuffer(), draw_arg,
                                                      mask);
}

}  // namespace gsys
