#include "gsys/gsysModelShaderArchive.h"

#include <basis/seadNew.h>
#include <cstring>
#include <heap/seadHeap.h>

#include <detail/aglPrivateResource.h>
#include <driver/aglGraphicsDriverMgr.h>
#include <nn/g3d/g3d_ResMaterial.h>
#include <nn/g3d/g3d_ResShaderFile.h>
#include <nn/g3d/g3d_ResShaderProgram.h>
#include <nn/g3d/g3d_ResShadingModel.h>

#include <nn/g3d/g3d_ResMaterialData.h>
#include "gsys/gsysG3dResShaderProgramEx.h"
#include "gsys/gsysORUtil.h"

namespace gsys {

ModelShaderArchive::ModelShaderArchive()
    : mBinary(nullptr), mShaderArchive(nullptr), mFlags(0), mName(), mProgramCount(0),
      mProgramSize(0) {}

// NON_MATCHING: register allocation only. The compiler spills the archive pointer to the stack
// and uses a slightly different stack frame, while the original keeps it in a callee-saved
// register. Every load, store and call is the same.
ModelShaderArchive::~ModelShaderArchive() {
    if (mShaderArchive != nullptr) {
        for (s32 i = 0; i < mShaderArchive->mShadingModelNum; ++i) {
            nn::g3d::ResShadingModel& model = mShaderArchive->mShadingModels[i];
            auto* cache = static_cast<ShaderProgramCache*>(model.mEx);
            if (cache == nullptr)
                continue;

            const s32 program_num = model.mProgramNum;
            for (s32 j = 0; j < program_num; ++j) {
                G3dResShaderProgramEx* program = cache->mPrograms[j];
                cache->mPrograms[j] = nullptr;
                for (s32 k = j + 1; k < program_num; ++k) {
                    if (cache->mPrograms[k] == program)
                        cache->mPrograms[k] = nullptr;
                }

                if (program != nullptr) {
                    program->destroy(&model.mPrograms[j]);
                    program->~G3dResShaderProgramEx();
                    operator delete(program);
                }
            }

            delete[] cache->mPrograms;
            delete cache;
            model.mEx = nullptr;
        }

        mShaderArchive->Cleanup(agl::driver::GraphicsDriverMgr::instance()->getDevice());
    }
}

void ModelShaderArchive::setBinary(void* binary) {
    mBinary = binary;
    mShaderArchive = nn::g3d::ResShaderFile::ResCast(binary)->mShaderArchive;
}

// NON_MATCHING: the compiler evaluates the four per-stage uniform block location comparisons
// with conditional selects and a running AND, while the original branches out after the first
// failing stage. The condition, the order of the checks and the result are the same.
void ModelShaderArchive::setup(sead::Heap* heap, sead::Heap* heap2) {
    mShaderArchive->Setup(agl::driver::GraphicsDriverMgr::instance()->getDevice(), nullptr, 0);

    sead::Heap* work_heap = agl::detail::PrivateResource::instance()->getWorkHeap();

    for (s32 i = 0; i < mShaderArchive->mShadingModelNum; ++i) {
        nn::g3d::ResShadingModel& model = mShaderArchive->mShadingModels[i];
        const s32 program_num = model.mProgramNum;

        auto* cache = new (heap, 8) ShaderProgramCache();
        cache->mFlags = 0;
        cache->mPrograms = new (heap, 8) G3dResShaderProgramEx*[program_num];
        model.mEx = cache;

        G3dResShaderProgramEx* program = new (heap, 8) G3dResShaderProgramEx();
        auto* shader_ptrs = static_cast<G3dResShaderProgramEx::ShaderPtr*>(
            work_heap->alloc(program_num * sizeof(G3dResShaderProgramEx::ShaderPtr)));

        bool valid = true;
        for (s32 j = 0; j < program_num; ++j) {
            cache->mPrograms[j] = nullptr;

            nn::g3d::ResShaderProgram* res = &model.mPrograms[j];
            shader_ptrs[j].update(res);

            for (s32 k = 0; k < j; ++k) {
                if (std::memcmp(&shader_ptrs[j], &shader_ptrs[k], sizeof(*shader_ptrs)) != 0)
                    continue;

                nn::g3d::ResShaderProgram* res_k = &model.mPrograms[k];
                if (cache->mPrograms[k]->merge(&model, res_k, res)) {
                    cache->mPrograms[j] = cache->mPrograms[k];
                    break;
                }
            }

            if (cache->mPrograms[j] != nullptr)
                continue;

            program->update(&model, res, heap, true);
            mProgramSize += program->mShaderSize & 0x3fff;
            cache->mPrograms[j] = program;

            for (s32 u = 0; u < 15; ++u) {
                for (s32 t = 0; t < agl::cShaderType_Num; ++t) {
                    const s8 loc = program->mUniformBlockLocations[u].getLocation(
                        static_cast<agl::ShaderType>(t));
                    if (loc != -1 && loc != u)
                        valid = false;
                }
            }

            program = new (heap, 8) G3dResShaderProgramEx();
            ++mProgramCount;
        }

        work_heap->free(shader_ptrs);

        if (program != nullptr) {
            program->~G3dResShaderProgramEx();
            operator delete(program);
        }

        if (valid)
            cache->mFlags |= 1;
    }

    mName = mShaderArchive->mName.Get()->GetData();
    ORUtil::setNodeMetaIcon(static_cast<sead::hostio::Node*>(this), ORUtil::Icon::Nw3DEditor5,
                            heap2);
}

nn::g3d::ResShaderProgram* ModelShaderArchive::getModelShader(int index) const {
    return reinterpret_cast<nn::g3d::ResShaderProgram*>(&mShaderArchive->mShadingModels[index]);
}

nn::g3d::ResShaderProgram*
ModelShaderArchive::searchModelShader(const nn::g3d::ResModel* model,
                                      const nn::g3d::ResMaterial* material) const {
    const nn::g3d::ResMaterialShaderKey* key =
        reinterpret_cast<const nn::g3d::ResMaterialData*>(material)->mShaderKey;
    if (key == nullptr)
        return nullptr;

    if (mName == key->mShadingModelName.Get()->GetData()) {
        return reinterpret_cast<const nn::g3d::ResShadingModel*>(this)->FindStaticOption(
            key->mStaticOption.Get()->GetData());
    }

    return nullptr;
}

}  // namespace gsys
