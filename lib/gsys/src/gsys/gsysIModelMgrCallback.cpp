#include "gsys/gsysIModelMgrCallback.h"

namespace gsys {

void IModelMgrCallback::onInitializeModelResource(ModelResource*) {}
void IModelMgrCallback::onAddModel(Model*) {}
void IModelMgrCallback::onAddModelUnit(ModelUnit*) {}
void IModelMgrCallback::initMaterialShaderParamCallbacks(ModelUnit*) {}
void IModelMgrCallback::onSetUpModelUnitMaterialAndShape(ModelUnit*, int, sead::Heap*) {}
void IModelMgrCallback::onAddModelScene(ModelScene*) {}
void IModelMgrCallback::onRemoveModel(Model*) {}
void IModelMgrCallback::callback7() {}
void IModelMgrCallback::callback8() {}
void IModelMgrCallback::callback9() {}
void IModelMgrCallback::onAddModelUnitNW(ModelUnit*, sead::Heap*) {}
void IModelMgrCallback::onRemoveModelUnitNW(ModelUnit*) {}

}  // namespace gsys
