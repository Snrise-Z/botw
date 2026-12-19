#include "gsys/gsysIModelMgrCallback.h"

namespace gsys {

void IModelMgrCallback::onInitializeModelResource(ModelResource*) {}
void IModelMgrCallback::onAddModel(Model*, sead::Heap*) {}
void IModelMgrCallback::onAddModelUnit(ModelUnit*) {}
void IModelMgrCallback::initMaterialShaderParamCallbacks(G3dResModelEx*, s32, sead::Heap*) {}
void IModelMgrCallback::onSetUpModelUnitMaterialAndShape(ModelUnit*, int, sead::Heap*) {}
void IModelMgrCallback::onAddModelScene(ModelScene*, sead::Heap*) {}
void IModelMgrCallback::onRemoveModel(Model*) {}
void IModelMgrCallback::callback7() {}
void IModelMgrCallback::callback8() {}
void IModelMgrCallback::onAddModelUnitDrawArray(ModelUnit*, ModelUnitDrawArray*, sead::Heap*) {}
void IModelMgrCallback::onAddModelUnitNW(ModelUnit*, sead::Heap*) {}
void IModelMgrCallback::onRemoveModelUnitNW(ModelUnit*) {}

}  // namespace gsys
