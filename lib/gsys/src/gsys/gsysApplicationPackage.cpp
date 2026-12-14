#include <gsys/gsysApplicationPackage.h>

#include <gsys/gsysModelShaderArchive.h>
#include <gsys/gsysORUtil.h>

namespace gsys {

SEAD_SINGLETON_DISPOSER_IMPL(ApplicationPackage)

ApplicationPackage::~ApplicationPackage() {
    delete mPackage;
}

void ApplicationPackage::initialize(sead::Heap* heap, sead::Heap* hio_heap) {
    ORUtil::setNodeMeta(this, ORUtil::Category::Appli, hio_heap);
}

void ApplicationPackage::setApplicationPackage(sead::ArchiveRes* res, sead::Heap* heap,
                                               sead::Heap* heap2) {
    mPackage = new (heap) Package;
    mPackage->initialize(res, mSystemModelShader, heap, heap2);
}

nn::g3d::ResShaderProgram*
ApplicationPackage::searchModelShader(const sead::SafeString& shading_model_name,
                                      const sead::SafeString& static_option_name) const {
    return mPackage->mModelShaderHolder.searchModelShader(shading_model_name, static_option_name);
}

nn::g3d::ResShaderProgram* ApplicationPackage::getInvalidModelShader() const {
    ModelShaderArchive* archive = mPackage->mModelShaderHolder.mInvalidModelShaderArchive;
    if (!archive)
        return nullptr;

    return archive->getModelShader(0);
}

ParticleConfig* ApplicationPackage::getParticleConfig() const {
    return &mPackage->mParticleConfig;
}

void ApplicationPackage::searchAglShaderFile(void** sharc, void** sharcb,
                                             const sead::SafeString& name) {
    mPackage->searchAglShaderFile(sharc, sharcb, name);
}

void ApplicationPackage::setSystemModelShader(sead::ArchiveRes* res) {
    mSystemModelShader = res;
}

const ModelSceneConfig&
ApplicationPackage::setupModelSceneConfig(const sead::SafeString& config_name) {
    return mPackage->mModelSceneConfigList.setup(config_name);
}

}  // namespace gsys
