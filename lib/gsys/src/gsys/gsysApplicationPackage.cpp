#include "gsys/gsysApplicationPackage.h"

#include <gsys/gsysModelShaderArchive.h>
#include <gsys/gsysORUtil.h>

#include "gsys/gsysModelResource.h"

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

void ApplicationPackage::searchAglShaderFile(void** sharcb, void** sharc,
                                             const sead::SafeString& name) {
    mPackage->searchAglShaderFile(sharcb, sharc, name);
}

void ApplicationPackage::setSystemModelShader(sead::ArchiveRes* res) {
    mSystemModelShader = res;
}

const ModelSceneConfig&
ApplicationPackage::setupModelSceneConfig(const sead::SafeString& config_name) {
    return mPackage->mModelSceneConfigList.setup(config_name);
}

// NON_MATCHING: the compiler places the SafeString temporaries used by the bfres and agl shader
// loops in a different stack slot than the original and schedules a few address computations
// differently; every call, load and store is identical.
void ApplicationPackage::Package::initialize(sead::ArchiveRes* res, sead::ArchiveRes* system_res,
                                             sead::Heap* heap, sead::Heap* heap2) {
    initializeFromArchive_(res, heap);
    // Called to force the package name string to be terminated before reading the rest.
    mPackageName->cstr();

    {
        sead::FixedSafeString<64> filename;
        getGmsConfFilename(&filename);
        mModelSceneConfigList.applyResouce(res->getFile(filename));
    }

    mModelShaderHolder.initialize(heap, heap2);

    {
        sead::FixedSafeString<64> filename;
        getPtlConfFilename(&filename);
        const void* ptl_conf = res->getFile(filename);
        mParticleConfig.initialize(heap, heap2);
        if (ptl_conf)
            mParticleConfig.applyResouce(ptl_conf);
    }

    const s32 shader_num = *mShaderNum;
    for (s32 i = 0; i < shader_num; i++) {
        const void* file = res->getFile(*mShaderFilesNamesInfo[i].mShaderBinary);
        if (file)
            mModelShaderHolder.addModelShaderArchive(const_cast<void*>(file), heap, heap2);
    }

    {
        sead::SafeString filename("gsys_minimum.bfsha");
        const void* file = system_res->getFile(filename);
        if (file) {
            ModelShaderArchive* archive =
                mModelShaderHolder.addModelShaderArchive(const_cast<void*>(file), heap, heap2);
            mModelShaderHolder.setInvalidModelShaderArchive(archive);
        }
    }

    const s32 bfres_num = *mBfresNum;
    for (s32 i = 0; i < bfres_num; i++) {
        const BfresInfo& info = mBfresInfos[i];
        sead::SafeString filename = *info.mFile;
        const void* file = res->getFile(filename);
        ModelResource::CreateArg arg(const_cast<void*>(file));
        ModelResource::create_(arg, heap);
    }

    const s32 agl_sharc_num = *mAglSharcNum;
    if (agl_sharc_num > 0) {
        mAglShaderResources.tryAllocBuffer(agl_sharc_num, heap);
        for (s32 i = 0; i < agl_sharc_num; i++) {
            const AglShaderInfo& info = mAglShadersInfo[i];
            sead::SafeString sharc_filename = *info.mSharc;
            sead::SafeString sharcb_filename = *info.mSharcb;
            mAglShaderResources[i].mSharc =
                sharc_filename.isEmpty() ? nullptr : res->getFile(sharc_filename);
            mAglShaderResources[i].mSharcb =
                sharcb_filename.isEmpty() ? nullptr : res->getFile(sharcb_filename);
        }
    }
}

void ApplicationPackage::Package::searchAglShaderFile(void** sharcb, void** sharc,
                                                      const sead::SafeString& name) {
    if (sharcb)
        *sharcb = nullptr;
    if (sharc)
        *sharc = nullptr;

    const s32 sharc_num = *mAglSharcNum;
    for (s32 i = 0; i < sharc_num; i++) {
        const AglShaderInfo& info = mAglShadersInfo[i];
        sead::FormatFixedSafeString<64> sharcb_filename("%s.sharcb", name.cstr());
        if (sharcb && *info.mSharcb == sharcb_filename)
            *sharcb = const_cast<void*>(mAglShaderResources[i].mSharcb);

        sead::FormatFixedSafeString<64> sharc_filename("%s.sharc", name.cstr());
        if (sharc && *info.mSharc == sharc_filename)
            *sharc = const_cast<void*>(mAglShaderResources[i].mSharc);
    }
}

ApplicationPackage::Package::~Package() = default;

}  // namespace gsys
