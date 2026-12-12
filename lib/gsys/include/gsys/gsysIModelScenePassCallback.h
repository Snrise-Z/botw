#pragma once

#include <basis/seadTypes.h>

namespace gsys {

class ModelScene;
class ModelSceneEnv;

class IModelScenePassCallback {
public:
    virtual void initializeModelSceneEnvObj(ModelSceneEnv* env) {}
    virtual void bindModelScene(ModelScene* scene) {}
    virtual void unbindModelScene(ModelScene* scene) {}
    virtual void clearModelSceneQueue(bool param) {}
    virtual void calcScene(float dt) {}
    virtual void calcSceneRenderFlags(u32 view_index) {}
    virtual void drawTerrainAndSkyOcclusionPass(u32 view_index) {}
    virtual void drawModelSceneOpa(u32 view_index) {}
    virtual void drawDeferredShadingAndAnalyzePasses(u32 view_index) {}
    virtual void drawSplitViewportAndDepthDownsample(u32 view_index) {}
    virtual void drawDebugOverlays(u32 view_index) {}
    virtual void calcModelSceneGPU(u32 view_index) {}
    virtual void calcModelSceneViewGPU(u32 view_index) {}
    virtual void resetModelSceneHostIO() {}
};

}  // namespace gsys
