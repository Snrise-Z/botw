#pragma once

#include <basis/seadTypes.h>

namespace agl {
class DrawContext;
}

namespace gsys {

class ModelScene;
class ModelSceneContext;
class ModelSceneEnv;

/// Callbacks for the individual phases of a model scene's update and rendering.
class IModelScenePassCallback {
public:
    virtual void initializeModelSceneEnvObj(ModelSceneEnv* env);
    virtual void bindModelScene(ModelScene* scene);
    virtual void unbindModelScene(ModelScene* scene);
    virtual void clearModelSceneQueue(bool param);
    virtual void calcModelSceneFrame(f32 dt);
    virtual void calcModelSceneCalcRenderView(u32 phase, ModelScene* scene,
                                              ModelSceneContext* context);
    virtual void drawModelSceneBG(agl::DrawContext* draw_context, u32 view_index, ModelScene* scene,
                                  ModelSceneContext* context);
    virtual void drawModelSceneOpa(agl::DrawContext* draw_context, u32 pass_index,
                                   ModelScene* scene, ModelSceneContext* context);
    virtual void drawModelSceneXlu(agl::DrawContext* draw_context, u32 pass_index,
                                   ModelScene* scene, ModelSceneContext* context);
    virtual void drawModelScenePfx(agl::DrawContext* draw_context, u32 pass_index,
                                   ModelScene* scene, ModelSceneContext* context);
    virtual void drawModelSceneFinalImage(agl::DrawContext* draw_context, u32 pass_index,
                                          ModelScene* scene, ModelSceneContext* context);
    virtual void calcModelSceneGPU(ModelScene* scene);
    virtual void calcModelSceneViewGPU(ModelSceneContext* context, ModelScene* scene);
    virtual void resetModelSceneHostIO();
};

}  // namespace gsys
