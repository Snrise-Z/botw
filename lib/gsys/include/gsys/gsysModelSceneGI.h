#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <utility/aglParameterIO.h>

#include "KingSystem/Graphics/aglLightMapMgr.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"
#include "gsys/gsysModelSceneEnv.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class TextureData;
}  // namespace agl

namespace agl::pfx {
class GlareFilter;
}  // namespace agl::pfx

namespace agl::env {
class CubeMapMgr;
class EnvObjMgr;
class EnvObjSetMgr;
}  // namespace agl::env

namespace agl::lght {
class LightPrePass;
class LocalLightMapObj;
}  // namespace agl::lght

namespace agl::utl {
class INamedObjMgr;
}

namespace gsys {

class Model;
class ModelNW;
class ModelSceneContext;
class ModelSceneEnv;
class ParticleScene;
class RenderBufferContext;
class LightProbeMgr;
class MaskedSpotLight;
class MaskedSpotLightRig;
class PointLight;
class PointLightRig;
class SpotLight;
class SpotLightRig;

template <typename T>
class LightRigObj;

/// The component that owns the scene's global illumination.
class ModelSceneGI : public ModelSceneComponent, public agl::utl::IParameterIO {
public:
    /// Bits of mLightPrePassFlags.
    enum LightPrePassFlag {
        LightPrePassFlag_TextureHalf = 1,
    };

    struct CalcLightPrePassCallbackArg;

    struct CreateArg {
        CreateArg();

        u32 mNumViews;                                   // 0x00
        agl::lght::LightMapMgr::CreateArg mLightMapArg;  // 0x08
        agl::env::EnvObjMgr* mEnvObjMgr;                 // 0x28
        agl::utl::INamedObjMgr* mSnapshotObjMgr;         // 0x30
        agl::env::EnvObjSetMgr* mEnvObjSetMgr;           // 0x38
    };
    KSYS_CHECK_SIZE_NX150(CreateArg, 0x40);

    ModelSceneGI();
    ~ModelSceneGI();

    void initialize(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2);
    void calcGPU();
    /// Updates the world-space lighting of the scene after the models moved.
    void calcWorld();
    /// Updates the light pre-pass of the scene.
    void calcLightPrePass(ParticleScene* particle_scene);
    void calcViewLightPrePass(const ModelSceneContext& context);
    void calcView(const ModelSceneContext& context);
    void calcViewLightProbe(const ModelSceneContext& context);
    void calcViewSSII(const ModelSceneContext& context);
    void calcViewLocalReflection(ModelSceneContext* context);
    void calcGPUDrawBackGround() const;
    void calcGPUDrawBackGround(ModelSceneContext* context) const;
    /// Draws the light map of the scene's background.
    void drawLightMap(agl::DrawContext* draw_context, const ModelSceneContext& context) const;
    /// Fills @a glare_filter with the point lights of the scene and writes their number to
    /// @a num.
    void setPointLightGlareFilter(int& num, agl::pfx::GlareFilter* glare_filter) const;
    /// Draws the environment cube map of the scene's background.
    void drawEnvCubeMap(agl::DrawContext* draw_context, const ModelSceneContext& context) const;
    /// Draws the planar reflection of the scene.
    void drawPlanarReflection(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    /// Draws the local reflection of the scene.
    void drawLocalReflection(agl::DrawContext* draw_context, ModelSceneContext* context,
                             const RenderBufferContext& buffer_context) const;
    void drawLightPrePass(agl::DrawContext* draw_context, ModelSceneContext* context,
                          const RenderBufferContext& buffer_context) const;
    bool isLightPrePassEnabled() const;
    /// True if the scene draws the screen space indirect lighting.
    bool isSSIIEnabled() const;
    /// True if the scene draws the local reflection (indirect) pass.
    bool isLocalReflectionEnabled() const;
    /// Draws the screen space indirect lighting with the light buffer of @a texture.
    void drawSSII(agl::DrawContext* draw_context, ModelSceneContext* context,
                  const RenderBufferContext& buffer_context, const agl::TextureData& texture) const;
    void drawSSSSS(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    /// Releases the light pre-pass textures of @a context.
    void releaseLightPrePass(const ModelSceneContext& context) const;
    /// Releases the screen space subsurface scattering textures of @a context.
    void releaseSSSSS(const ModelSceneContext& context) const;
    /// Releases the planar reflection textures of @a context.
    void releasePlanarReflection(const ModelSceneContext& context) const;
    /// Releases the local reflection textures of @a context.
    void releaseLocalReflection(const ModelSceneContext& context) const;
    /// Copies the render buffer of @a context for the local reflection pass.
    void copyForLocalReflection(agl::DrawContext* draw_context, ModelSceneContext* context,
                                const agl::TextureData& texture) const;
    /// Copies the render buffer of @a context for the reprojection of the SSII pass.
    void copyForSSIIReprojection(agl::DrawContext* draw_context, ModelSceneContext* context,
                                 const RenderBufferContext& buffer_context) const;
    bool isCubeMapReady() const;
    /// The cube map manager of the scene, or nullptr when the scene has no cube maps.
    agl::env::CubeMapMgr* getCubeMapMgr();
    /// True if the scene renders a planar reflection.
    bool isPlanarReflectionEnabled() const;
    void setSceneMaterial(ModelNW* model);

    /// Records that \a obj has to be uploaded with the light probe data of \a pos on the next
    /// world update.
    void pushBack(const sead::Vector3f& pos, agl::lght::LocalLightMapObj* obj);

    /// Allocates a point light rig object for \a rig.
    LightRigObj<PointLight>* alloc(PointLightRig* rig);
    /// Returns a point light rig object to \a rig's free list.
    void free(PointLightRig* rig, Model* model, int index);

    /// Allocates a spot light rig object for \a rig.
    LightRigObj<SpotLight>* alloc(SpotLightRig* rig);
    /// Returns a spot light rig object to \a rig's free list.
    void free(SpotLightRig* rig, Model* model, int index);

    /// Allocates a masked spot light rig object for \a rig.
    LightRigObj<MaskedSpotLight>* alloc(MaskedSpotLightRig* rig);
    /// Returns a masked spot light rig object to \a rig's free list.
    void free(MaskedSpotLightRig* rig, Model* model, int index);

    /// Unbinds the locational light manager's light pre-pass callback.
    void resetCalcLightPrePassCallback() {
        new (&mCalcLightPrePassCallback) sead::AnyDelegate1<CalcLightPrePassCallbackArg&>;
    }

private:
    friend class ModelDynamicEnvInfo;
    friend class ModelScene;
    friend class ModelSceneEnv::AreaEnvGetter;

    u8 _420[0x438 - 0x420];         // 0x420
    LightProbeMgr* mLightProbeMgr;  // 0x438
    u8 _440[0x8];                   // 0x440
    /// Flags of the light pre-pass; bit 0 is set when its textures are half resolution.
    u16 mLightPrePassFlags;  // 0x448
    u8 _44a[0x450 - 0x44a];  // 0x44a
    /// The light pre-pass of the scene; its contexts hold the light buffers per view.
    agl::lght::LightPrePass* mLightPrePass;  // 0x450
    agl::lght::LightMapMgr* mLightMapMgr;    // 0x458
    u8 _460[0x660 - 0x460];                  // 0x460
    /// The light map objects recorded by pushBack().
    u32 mNumLightMapObjs;                         // 0x660
    u8 _664[0x8 - 0x4];                           // 0x664
    agl::lght::LocalLightMapObj** mLightMapObjs;  // 0x668
    u8 _670[0x690 - 0x670];                       // 0x670
    /// Callback run while calculating the light pre-pass; bound by LocationalLightMgr.
    sead::AnyDelegate1<CalcLightPrePassCallbackArg&> mCalcLightPrePassCallback;  // 0x690
};
KSYS_CHECK_SIZE_NX150(ModelSceneGI, 0x6b0);

}  // namespace gsys
