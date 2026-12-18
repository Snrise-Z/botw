#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <gfx/seadCamera.h>
#include <gsys/gsysIModelProcedural.h>
#include <gsys/gsysIModelScenePassCallback.h>
#include <gsys/gsysIResourceEditor.h>
#include <gsys/gsysIResourceEditorCallback.h>
#include <gsys/gsysModelScene.h>
#include <heap/seadDisposer.h>
#include <mc/seadJobQueue.h>
#include "KingSystem/Graphics/gfxShadowCascadeCtrl.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

class FarModelCullMgr;
class GrudgeRenderer;
class MapRenderer;
class SkyOcclusion;

// NON_MATCHING (see uking::action::EventChangeShadowNearAndFar::calc_): the mismatch-comment
// checker resolves that function to this header because its first instruction is the inlined
// System::instance() below.
class System : public gsys::IResourceEditorCallback,
               public gsys::IModelScenePassCallback,
               public gsys::IModelProcedural,
               public gsys::IResourceEditor {
    SEAD_SINGLETON_DISPOSER(System)
    System();

public:
    ~System() override;

    void calcModelSceneFrame(float dt) override;
    void calcModelSceneCalcRenderView(u32 phase, gsys::ModelScene* scene,
                                      gsys::ModelSceneContext* context) override;
    void drawModelSceneBG(agl::DrawContext* draw_context, u32 view_index, gsys::ModelScene* scene,
                          gsys::ModelSceneContext* context) override;
    void drawModelSceneOpa(agl::DrawContext* draw_context, u32 pass_index, gsys::ModelScene* scene,
                           gsys::ModelSceneContext* context) override;
    void drawModelSceneXlu(agl::DrawContext* draw_context, u32 pass_index, gsys::ModelScene* scene,
                           gsys::ModelSceneContext* context) override;
    void drawModelScenePfx(agl::DrawContext* draw_context, u32 pass_index, gsys::ModelScene* scene,
                           gsys::ModelSceneContext* context) override;
    void drawModelSceneFinalImage(agl::DrawContext* draw_context, u32 pass_index,
                                  gsys::ModelScene* scene,
                                  gsys::ModelSceneContext* context) override;

    void drawProcedural(int index, gsys::ModelRenderCache* cache) override;

    sead::JobQueue& getRendererQueue() { return mRendererQueue; }
    sead::FixedSizeJQ& getRendererLodQueue() { return mRendererLodQueue; }
    sead::FixedSizeJQ& getRenderer2Queue() { return mRenderer2Queue; }
    void setRendererActive(bool active) { mRendererActive = active; }

    /// Returns the main model scene.
    gsys::ModelScene* getModelScene() const { return mModelScenes.unsafeAt(0); }
    /// Returns the model scene at the given index, or nullptr if there is none.
    gsys::ModelScene* getModelSceneAt(s32 index) const { return mModelScenes.at(index); }

    /// Returns the cascade shadow controller, or nullptr if it has not been created yet.
    ShadowCascadeCtrl* getShadowCascadeCtrl() const { return mShadowCascadeCtrl; }
    /// Returns the sky occlusion renderer, or nullptr if it has not been created yet.
    SkyOcclusion* getSkyOcclusion() const { return mSkyOcclusion; }

    /// Returns the game camera used for the sky/effect calculation.
    sead::LookAtCamera* getCamera() { return &mCamera; }

    /// Returns the map renderer, or nullptr if it has not been created yet.
    MapRenderer* getMapRenderer() const { return mMapRenderer; }
    /// Returns the grudge renderer, or nullptr if it has not been created yet.
    GrudgeRenderer* getGrudgeRenderer() const { return mGrudgeRenderer; }
    /// Returns the far model culling manager, or nullptr if it has not been created yet.
    FarModelCullMgr* getFarModelCullMgr() const { return mFarModelCullMgr; }

private:
    u8 _118[0x150 - 0x118];                         // 0x118
    sead::PtrArray<gsys::ModelScene> mModelScenes;  // 0x150
    u8 _160[0x1e8 - 0x160];                         // 0x160
    sead::JobQueue mRendererQueue;                  // 0x1e8
    u8 _268[0x280 - 0x268];                         // 0x268
    bool mRendererActive;                           // 0x280
    u8 _281[0x288 - 0x281];                         // 0x281
    sead::FixedSizeJQ mRendererLodQueue;            // 0x288
    u8 _328[0x388 - 0x328];                         // 0x328 (the model managers start here)

    MapRenderer* mMapRenderer;          // 0x388
    u8 _390[0x3a0 - 0x390];             // 0x390
    GrudgeRenderer* mGrudgeRenderer;    // 0x3a0
    FarModelCullMgr* mFarModelCullMgr;  // 0x3a8

    sead::FixedSizeJQ mRenderer2Queue;      // 0x3b0
    u8 _450[0xa98 - 0x450];                 // 0x450
    ShadowCascadeCtrl* mShadowCascadeCtrl;  // 0xa98
    u8 _aa0[0xab0 - 0xaa0];                 // 0xaa0
    SkyOcclusion* mSkyOcclusion;            // 0xab0
    u8 _ab8[0xe18 - 0xab8];                 // 0xab8
    sead::LookAtCamera mCamera;             // 0xe18
    u8 _e18_end[0xfe8 - 0xe18 - sizeof(sead::LookAtCamera)];
};

KSYS_CHECK_SIZE_NX150(System, 0xfe8);

}  // namespace ksys::gfx
