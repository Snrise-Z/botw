#include "gsys/gsysIModelScenePassCallback.h"

namespace gsys {

void IModelScenePassCallback::initializeModelSceneEnvObj(ModelSceneEnv*) {}
void IModelScenePassCallback::bindModelScene(ModelScene*) {}
void IModelScenePassCallback::unbindModelScene(ModelScene*) {}
void IModelScenePassCallback::clearModelSceneQueue(bool) {}
void IModelScenePassCallback::calcModelSceneFrame(f32) {}
void IModelScenePassCallback::calcModelSceneCalcRenderView(u32) {}
void IModelScenePassCallback::drawModelSceneBG(agl::DrawContext*, u32, ModelScene*,
                                               ModelSceneContext*) {}
void IModelScenePassCallback::drawModelSceneOpa(u32) {}
void IModelScenePassCallback::drawModelSceneXlu(u32) {}
void IModelScenePassCallback::drawModelScenePfx(u32) {}
void IModelScenePassCallback::drawModelSceneFinalImage(u32) {}
void IModelScenePassCallback::calcModelSceneGPU(ModelScene*) {}
void IModelScenePassCallback::calcModelSceneViewGPU(ModelSceneContext*, ModelScene*) {}
void IModelScenePassCallback::resetModelSceneHostIO() {}

}  // namespace gsys
