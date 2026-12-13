#pragma once

#include <basis/seadTypes.h>

namespace gsys {

class ModelScene;
class ModelSceneEnv;

/// Callbacks for the individual phases of a model scene's update and rendering.
class IModelScenePassCallback {
public:
    virtual void initializeModelSceneEnvObj(ModelSceneEnv* env);
    virtual void bindModelScene(ModelScene* scene);
    virtual void unbindModelScene(ModelScene* scene);
    virtual void clearModelSceneQueue(bool param);
    virtual void calcModelSceneFrame(f32 dt);
    virtual void calcModelSceneCalcRenderView(u32 view_index);
    virtual void drawModelSceneBG(u32 view_index);
    virtual void drawModelSceneOpa(u32 view_index);
    virtual void drawModelSceneXlu(u32 view_index);
    virtual void drawModelScenePfx(u32 view_index);
    virtual void drawModelSceneFinalImage(u32 view_index);
    virtual void calcModelSceneGPU(u32 view_index);
    virtual void calcModelSceneViewGPU(u32 view_index);
    virtual void resetModelSceneHostIO();
};

}  // namespace gsys
