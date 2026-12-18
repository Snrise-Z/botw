#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Graphics/aglViewFrustumCulling.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"
#include "gsys/gsysModelSceneContext.h"

namespace sead::ptcl {
class PtclSystem;
}

namespace agl {
class DrawContext;
}

namespace gsys {

class ModelRenderContext;
class ModelSceneContext;
class ParticleCS;

/// The view that the particles of a draw list are rendered for, together with the settings of the
/// particle pass that is drawn.
///
/// Only the parts used by the particle manager, ParticleCS and the model scene context are
/// modelled so far; the remaining regions are kept as untyped padding.
class ParticleDrawArg {
public:
    ParticleDrawArg(s32);
    virtual ~ParticleDrawArg();

    /// Binds the particle system's textures and render targets to the draw argument.
    void applySystem(sead::ptcl::PtclSystem* system);

    /// Adds a particle group to the list the argument draws.
    void addParticleGroup(s32 group);
    /// Empties the list of particle groups the argument draws.
    void clearParticleGroup();

private:
    friend class ParticleCS;
    friend class ModelSceneContext;
    friend class ModelScene;

    const agl::TextureSampler* mParticleTexture0;  // 0x008
    const agl::TextureSampler* mParticleTexture1;  // 0x010
    const agl::TextureSampler* mParticleTexture2;  // 0x018

    u8 _20[0x88 - 0x20];  // 0x020

    /// The view matrix of the view the particles are drawn for.
    sead::Matrix34f mViewMatrix;  // 0x088
    /// Copy of mViewMatrix that drawFinalImage refreshes at the end of the frame.
    sead::Matrix34f mPrevViewMatrix;  // 0x0b8
    /// The projection matrix of the view the particles are drawn for.
    sead::Matrix44f mProjectionMatrix;  // 0x0e8
    /// The camera position in world space, computed from the view matrix.
    sead::Vector3f mCameraPosition;  // 0x128
    /// Copy of mCameraPosition that drawFinalImage refreshes at the end of the frame.
    sead::Vector3f mPrevCameraPosition;  // 0x134

    /// The aspect ratio of the frustum of the view.
    f32 mFrustumAspect;  // 0x140
    /// The vertical field of view of the frustum of the view.
    f32 mFrustumFovy;  // 0x144
    /// The tangent of half the vertical field of view, or the frustum height if the projection is
    /// orthographic.
    f32 mFrustumTanHalfFovy;  // 0x148
    /// The projection offset of the frustum of the view.
    f32 mFrustumOffsetX;  // 0x14c
    f32 mFrustumOffsetY;  // 0x150

    u8 _154[0x564 - 0x154];  // 0x154

    /// The particle groups that are drawn for this argument.
    s32 mParticleGroupList[0x20];  // 0x564
    /// The number of particle groups that are drawn for this argument.
    s32 mParticleGroupCount;  // 0x5e4

    /// The near distance of the view the particles are drawn for.
    f32 mNear;  // 0x5e8
    /// The far distance of the view the particles are drawn for.
    f32 mFar;  // 0x5ec

    u8 _5f0[0x620 - 0x5f0];  // 0x5f0

    /// The particle pass the draw list is drawn with.
    ParticlePass mPass;  // 0x620
    /// The shader variation the draw list is drawn with.
    ParticleShaderType mShaderType;  // 0x624
    /// The pass type that is drawn when only alpha-tested particles are drawn.
    PtclAOnlyPassType mAlphaTestPass;  // 0x628

    u8 _62c[0x630 - 0x62c];  // 0x62c
    /// The draw context the particles are drawn with.
    agl::DrawContext* mDrawContext;  // 0x630

    agl::TextureSampler mWaterPostSampler;  // 0x638
    agl::RenderTargetColor mWaterColor;     // 0x7a8
    agl::RenderBuffer mWaterBuffer;         // 0x920
    agl::TextureData* mWaterTexture;        // 0x988
    agl::TextureSampler mWaterSampler;      // 0x990

    agl::RenderTargetColor mMetaballColorA;  // 0xb00
    agl::RenderBuffer mMetaballBufferA;      // 0xc78
    agl::TextureData* mMetaballTextureA;     // 0xce0
    agl::TextureSampler mMetaballSamplerA;   // 0xce8

    agl::RenderTargetColor mMetaballColorB;  // 0xe58
    agl::RenderBuffer mMetaballBufferB;      // 0xfd0
    agl::TextureData* mMetaballTextureB;     // 0x1038

    u8 _1040[0x1044 - 0x1040];  // 0x1040
    /// The shader mode the particles are drawn in.
    u32 mShaderMode;                      // 0x1044
    ModelRenderContext* mRenderContext;   // 0x1048
    u8 _1050[0x1060 - 0x1050];            // 0x1050
    agl::RenderTargetDepth mDepthBuffer;  // 0x1060
    /// The frustum of the view the particles are drawn for.
    const agl::cull::ViewFrustumCulling* mFrustumCulling;  // 0x11d8
    u8 _11e0[0x11e8 - 0x11e0];                             // 0x11e0
};
KSYS_CHECK_SIZE_NX150(ParticleDrawArg, 0x11e8);

}  // namespace gsys
