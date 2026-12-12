#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysIModelProcedural.h>
#include <gsys/gsysIModelScenePassCallback.h>
#include <gsys/gsysIResourceEditor.h>
#include <gsys/gsysIResourceEditorCallback.h>
#include <heap/seadDisposer.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::gfx {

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

private:
    u8 _118[0xfe8 - 0x118];
};

KSYS_CHECK_SIZE_NX150(System, 0xfe8);

}  // namespace ksys::gfx
