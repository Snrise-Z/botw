#include "gsys/gsysApplicationPackage.h"

#include "gsys/gsysModelResource.h"

namespace gsys {

// NON_MATCHING: the compiler places the SafeString temporaries used by the bfres and agl shader
// loops in a different stack slot than the original and schedules a few address computations
// differently; every call, load and store is identical.
void ApplicationPackage::Package::initialize(sead::ArchiveRes* res, sead::ArchiveRes* minimum_res,
                                             sead::Heap* heap, sead::Heap* hio_heap) {
    initializeFromArchive_(res, heap);
    // Called to force the package name string to be terminated before reading the rest.
    mPackageName->cstr();

    {
        sead::FixedSafeString<64> filename;
        getGmsConfFilename(&filename);
        mModelSceneConfigList.applyResouce(res->getFile(filename));
    }

    mModelShaderHolder.initialize(heap, hio_heap);

    {
        sead::FixedSafeString<64> filename;
        getPtlConfFilename(&filename);
        const void* ptl_conf = res->getFile(filename);
        mParticleConfig.initialize(heap, hio_heap);
        if (ptl_conf)
            mParticleConfig.applyResouce(ptl_conf);
    }

    const s32 shader_num = *mShaderNum;
    for (s32 i = 0; i < shader_num; i++) {
        const void* file = res->getFile(*mShaderFilesNamesInfo[i].mShaderBinary);
        if (file)
            mModelShaderHolder.addModelShaderArchive(const_cast<void*>(file), heap, hio_heap);
    }

    {
        sead::SafeString filename("gsys_minimum.bfsha");
        const void* file = minimum_res->getFile(filename);
        if (file) {
            ModelShaderArchive* archive =
                mModelShaderHolder.addModelShaderArchive(const_cast<void*>(file), heap, hio_heap);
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
        mAglShaderFiles.tryAllocBuffer(agl_sharc_num, heap);
        for (s32 i = 0; i < agl_sharc_num; i++) {
            const AglShaderInfo& info = mAglShadersInfo[i];
            sead::SafeString sharc_filename = *info.mSharc;
            sead::SafeString sharcb_filename = *info.mSharcb;
            mAglShaderFiles[i].sharc = sharc_filename.isEmpty() ?
                                           nullptr :
                                           const_cast<void*>(res->getFile(sharc_filename));
            mAglShaderFiles[i].sharcb = sharcb_filename.isEmpty() ?
                                            nullptr :
                                            const_cast<void*>(res->getFile(sharcb_filename));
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
            *sharcb = mAglShaderFiles[i].sharcb;

        sead::FormatFixedSafeString<64> sharc_filename("%s.sharc", name.cstr());
        if (sharc && *info.mSharc == sharc_filename)
            *sharc = mAglShaderFiles[i].sharc;
    }
}

ApplicationPackage::Package::~Package() = default;

}  // namespace gsys
