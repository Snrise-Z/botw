#include "gsys/gsysIModelScenePassCallback.h"

namespace gsys {

void IModelScenePassCallback::initializeModelSceneEnvObj(ModelSceneEnv*) {}
void IModelScenePassCallback::bindModelScene(ModelScene*) {}
void IModelScenePassCallback::unbindModelScene(ModelScene*) {}
void IModelScenePassCallback::clearModelSceneQueue(bool) {}
void IModelScenePassCallback::calcModelSceneFrame(f32) {}
void IModelScenePassCallback::calcModelSceneCalcRenderView(u32) {}
void IModelScenePassCallback::drawModelSceneBG(u32) {}
void IModelScenePassCallback::drawModelSceneOpa(u32) {}
void IModelScenePassCallback::drawModelSceneXlu(u32) {}
void IModelScenePassCallback::drawModelScenePfx(u32) {}
void IModelScenePassCallback::drawModelSceneFinalImage(u32) {}
void IModelScenePassCallback::calcModelSceneGPU(u32) {}
void IModelScenePassCallback::calcModelSceneViewGPU(u32) {}
void IModelScenePassCallback::resetModelSceneHostIO() {}

}  // namespace gsys
