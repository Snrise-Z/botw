#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelSceneComponent.h"
#include "gsys/gsysOfxRig.h"

namespace sead {
class Heap;
}

namespace agl {
class DrawContext;
class TextureData;
}  // namespace agl

namespace agl::env {
class EnvObjMgr;
}

namespace agl::fx {
class Cloud;
class DecalAoMgr;
class DecalDrawer;
class DecalSimple;
class DecalTrailMgr;
class NormalDrawer;
class OccludedEffectMgr;
class RadialBlur;
class VolumeMask;
}  // namespace agl::fx

namespace agl::sdw {
class ShadowPrePass;
}

namespace gsys {

class EffectModelDrawMgr;
class Model;
class ModelRenderContext;
class ModelSceneContext;
class ModelSceneShadow;
class OfxLensFlareImpl;
class OfxLensFlareRig;
class OfxLargeLensFlareImpl;
class OfxLargeLensFlareRig;
class ParticleScene;
class RenderBufferContext;

/// The component that owns the scene's post effects.
class ModelSceneFx : public ModelSceneComponent, public agl::utl::IParameterObj {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumViews;  // 0x00
    };

    /// Owns the occluded effect instances and hooks belonging to a rig type.
    template <typename Rig, typename Impl>
    class OfxResMgr {
        using Obj = typename OfxRig<Impl>::OfxObj;
        using Hook = typename OfxRig<Impl>::OfxHook;

    public:
        OfxResMgr() = default;
        virtual ~OfxResMgr();

        void initialize(int num_objs, int num_hooks, agl::env::EnvObjMgr* env_obj_mgr,
                        agl::fx::OccludedEffectMgr* ofx_mgr, sead::Heap* heap);
        void update();
        /// Releases the hooks of the rig that are bound to the given unit of the model.
        void release(OfxRig<Impl>* rig, Model* model, s32 index);

        /// Binding requires an available hook; neither the pool nor the caller handles exhaustion.
        Hook* allocHook() {
            Hook* hook = mFreeHooks.popBack();
            mUsedHooks.pushBack(hook);
            return hook;
        }

    private:
        void freeHook(Hook* hook) {
            s32 index = 0;
            for (Hook& used : mUsedHooks) {
                if (&used == hook) {
                    mUsedHooks.erase(index);
                    mFreeHooks.pushBack(hook);
                    hook->unbind();
                    return;
                }
                ++index;
            }
        }

        sead::PtrArray<Hook> mFreeHooks;  // 0x08
        sead::PtrArray<Hook> mUsedHooks;  // 0x18
        sead::PtrArray<Obj> mFreeObjs;    // 0x28
        sead::PtrArray<Obj> mUsedObjs;    // 0x38
        sead::Buffer<Hook> mHookBuffer;   // 0x48
        sead::Buffer<Obj> mObjBuffer;     // 0x58
    };

    ModelSceneFx();
    ~ModelSceneFx();

    OfxResMgr<OfxLensFlareRig, OfxLensFlareImpl>& getOfxLensFlareResMgr() {
        return *mOfxLensFlareResMgr;
    }
    OfxResMgr<OfxLargeLensFlareRig, OfxLargeLensFlareImpl>& getOfxLargeLensFlareResMgr() {
        return *mOfxLargeLensFlareResMgr;
    }

    void bind(Model* model) override;
    void unbind(Model* model) override;
    void initialize(const CreateArg& arg, agl::env::EnvObjMgr* env_obj_mgr, sead::Heap* heap,
                    sead::Heap* heap2);
    /// Updates the occluded effects of the scene.
    void calcOccludedEffect(ParticleScene* particle_scene);
    /// Updates the decals of the scene.
    void calcDecal();
    /// Updates the effects of the scene.
    void calc(ParticleScene* particle_scene);
    void calcView(const ModelSceneContext& scene_context);
    void calcViewOccludedEffect(const ModelSceneContext& scene_context);
    void calcGPU();
    void calcViewGPU(const ModelSceneContext& context) override;
    void attachHostIO(sead::hostio::Node* node) override;
    /// Draws the decals of the scene's background.
    void drawDecalBG(agl::DrawContext* draw_context, ModelSceneContext* context) const;
    /// Draws the decals of the scene.
    void drawDecal(agl::DrawContext* draw_context, ModelSceneContext* context,
                   const RenderBufferContext& buffer_context, const ModelSceneShadow* shadow) const;
    /// Draws the decal trails into the shadow pre-pass alpha texture.
    void drawDecalTrailShadowPrePassAlpha(agl::DrawContext* draw_context, s32 view_index,
                                          const RenderBufferContext& buffer_context,
                                          const agl::sdw::ShadowPrePass* shadow_pre_pass,
                                          const agl::TextureData* texture) const;
    /// Draws the decal trails of the view with the given index.
    void drawDecalTrail(agl::DrawContext* draw_context, s32 view_index,
                        const RenderBufferContext& buffer_context) const;
    /// Draws the normal modification of the water effect.
    void drawWaterNormalModify(agl::DrawContext* draw_context, ModelSceneContext* context,
                               const RenderBufferContext& buffer_context) const;
    void releaseWaterNormalModify(s32 view_index) const;
    /// Draws the volume mask of the scene.
    void drawVolumeMask(agl::DrawContext* draw_context, ModelSceneContext* context,
                        const RenderBufferContext& buffer_context,
                        const ModelSceneShadow* shadow) const;
    /// Releases the volume mask textures of the view with the given index.
    void releaseVolumeMaskTexture(s32 view_index) const;
    void drawOccludedEffect(agl::DrawContext* draw_context, const ModelSceneContext& context) const;
    void drawRadialBlur(agl::DrawContext* draw_context, ModelSceneContext* context,
                        const agl::TextureData& texture) const;
    void drawRadialBlur2D(agl::DrawContext* draw_context, ModelSceneContext* context,
                          const agl::TextureData& texture0, const agl::TextureData& texture1) const;
    void drawDebug(agl::DrawContext* draw_context, const ModelSceneContext& context) const override;

    /// True if the scene has a cloud effect to draw.
    bool isCloudEnabled() const;
    /// True if the scene has decals to draw.
    bool isDecalEnabled() const;
    /// True if the scene has a volume mask to draw.
    bool isVolumeMaskEnabled() const;
    /// True if the cloud effect is drawn into the reduced quarter buffer.
    bool isCloudDrawReduceBufffer() const;
    /// True if the cloud effect allocates the reduced quarter buffer itself.
    bool isCloudDrawAllocBufffer() const;
    void drawCloud(agl::DrawContext* draw_context, const ModelSceneContext* scene_context) const;

private:
    friend class ModelScene;

    /// The environment object manager the scene's effects are taken from.
    agl::env::EnvObjMgr* mEnvObjMgr = nullptr;  // 0x280
    /// The manager of the occluded effects of the scene.
    agl::fx::OccludedEffectMgr* mOfxMgr = nullptr;  // 0x288
    /// The radial blur effect of the scene.
    agl::fx::RadialBlur* mRadialBlur = nullptr;  // 0x290
    /// The decal drawer of the scene.
    agl::fx::DecalDrawer* mDecalDrawer = nullptr;  // 0x298
    /// The simple decals the decal drawer draws.
    agl::fx::DecalSimple* mDecalSimple = nullptr;  // 0x2a0
    /// The decal trail manager of the scene.
    agl::fx::DecalTrailMgr* mDecalTrailMgr = nullptr;  // 0x2a8
    /// The decal AO manager of the scene.
    agl::fx::DecalAoMgr* mDecalAoMgr = nullptr;  // 0x2b0
    /// The render contexts of the decal AO textures.
    ModelRenderContext** mDecalAoRenderContexts = nullptr;  // 0x2b8
    /// The drawer that turns the height texture of the water into a normal texture.
    agl::fx::NormalDrawer* mNormalDrawer = nullptr;  // 0x2c0
    /// The cloud effect of the scene.
    agl::fx::Cloud* mCloud = nullptr;  // 0x2c8
    /// The volume mask effect of the scene.
    agl::fx::VolumeMask* mVolumeMask = nullptr;  // 0x2d0
    /// The scale applied to the cloud dome's texture coordinates.
    f32 mCloudTexScale = 1.0f;  // 0x2d8
    /// The manager that draws the effect models of the scene.
    EffectModelDrawMgr* mEffectModelDrawMgr = nullptr;  // 0x2e0
    /// Not used by the decompiled code.
    u8 _2e8[8] = {};  // 0x2e8
    /// The occluded effect resources of the lens flare rigs.
    OfxResMgr<OfxLensFlareRig, OfxLensFlareImpl>* mOfxLensFlareResMgr = nullptr;  // 0x2f0
    /// The occluded effect resources of the large lens flare rigs.
    OfxResMgr<OfxLargeLensFlareRig, OfxLargeLensFlareImpl>* mOfxLargeLensFlareResMgr =
        nullptr;  // 0x2f8
};
KSYS_CHECK_SIZE_NX150(ModelSceneFx, 0x300);

}  // namespace gsys
