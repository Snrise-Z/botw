#include "gsys/gsysIModelScenePassCallback.h"

namespace gsys {

void IModelScenePassCallback::initializeModelSceneEnvObj(ModelSceneEnv*) {}
void IModelScenePassCallback::bindModelScene(ModelScene*) {}
void IModelScenePassCallback::unbindModelScene(ModelScene*) {}
void IModelScenePassCallback::clearModelSceneQueue(bool) {}
void IModelScenePassCallback::calcModelSceneFrame(f32) {}
void IModelScenePassCallback::calcModelSceneCalcRenderView(u32, ModelScene*, ModelSceneContext*) {}
void IModelScenePassCallback::drawModelSceneBG(agl::DrawContext*, u32, ModelScene*,
                                               ModelSceneContext*) {}
void IModelScenePassCallback::drawModelSceneOpa(agl::DrawContext*, u32, ModelScene*,
                                                ModelSceneContext*) {}
void IModelScenePassCallback::drawModelSceneXlu(agl::DrawContext*, u32, ModelScene*,
                                                ModelSceneContext*) {}
void IModelScenePassCallback::drawModelScenePfx(agl::DrawContext*, u32, ModelScene*,
                                                ModelSceneContext*) {}
void IModelScenePassCallback::drawModelSceneFinalImage(agl::DrawContext*, u32, ModelScene*,
                                                       ModelSceneContext*) {}
void IModelScenePassCallback::calcModelSceneGPU(ModelScene*) {}
void IModelScenePassCallback::calcModelSceneViewGPU(ModelSceneContext*, ModelScene*) {}
void IModelScenePassCallback::resetModelSceneHostIO() {}

}  // namespace gsys
