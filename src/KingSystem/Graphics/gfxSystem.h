#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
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

    void calcScene(float dt) override;
    void calcSceneRenderFlags(u32 view_index) override;
    void drawTerrainAndSkyOcclusionPass(u32 view_index) override;
    void drawModelSceneOpa(u32 view_index) override;
    void drawDeferredShadingAndAnalyzePasses(u32 view_index) override;
    void drawSplitViewportAndDepthDownsample(u32 view_index) override;
    void drawDebugOverlays(u32 view_index) override;

    void setupRenderPassViewProj(int view_index, void* view_proj) override;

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

private:
    u8 _118[0x150 - 0x118];                         // 0x118
    sead::PtrArray<gsys::ModelScene> mModelScenes;  // 0x150
    u8 _160[0x1e8 - 0x160];                         // 0x160
    sead::JobQueue mRendererQueue;                  // 0x1e8
    u8 _268[0x280 - 0x268];                         // 0x268
    bool mRendererActive;                           // 0x280
    u8 _281[0x288 - 0x281];                         // 0x281
    sead::FixedSizeJQ mRendererLodQueue;            // 0x288
    sead::FixedSizeJQ mRenderer2Queue;              // 0x328
    u8 _3c8[0xa98 - 0x3c8];                         // 0x3c8
    ShadowCascadeCtrl* mShadowCascadeCtrl;          // 0xa98
    u8 _aa0[0xfe8 - 0xaa0];                         // 0xaa0
};

KSYS_CHECK_SIZE_NX150(System, 0xfe8);

}  // namespace ksys::gfx
