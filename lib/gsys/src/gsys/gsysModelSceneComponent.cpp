#include <gsys/gsysModelSceneComponent.h>

namespace gsys {

ModelSceneComponent::ModelSceneComponent() = default;

ModelSceneComponent::~ModelSceneComponent() = default;

void ModelSceneComponent::bind(Model*) {}

void ModelSceneComponent::unbind(Model*) {}

void ModelSceneComponent::preCalcView(ModelSceneContext*) {}

void ModelSceneComponent::calcViewGPU(const ModelSceneContext&) {}

void ModelSceneComponent::drawDebug(agl::DrawContext*, const ModelSceneContext&) const {}

void ModelSceneComponent::attachHostIO(sead::hostio::Node*) {}

void ModelSceneComponent::initializeComponent(const ModelSceneConfig* config, sead::Heap*) {
    mConfig = config;
}

// NON_MATCHING: the temporary SafeString for the debug texture page name is initialised in a
// different instruction order (a scheduling difference only).
void ModelSceneComponent::setUpComponent(s32 size, sead::Heap*, sead::Heap* heap2) {
    sead::SafeString name = sead::SafeString::cEmptyString;
    mDebugTexturePage.setUp(size, name, heap2);
}

}  // namespace gsys
