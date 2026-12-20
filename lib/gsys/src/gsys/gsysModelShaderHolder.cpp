#include <gsys/gsysModelShaderHolder.h>

#include <basis/seadNew.h>
#include <nn/g3d/g3d_ResFile.h>

#include <nn/g3d/g3d_ResShadingModel.h>
#include "gsys/gsysModelShaderArchive.h"
#include "gsys/gsysORUtil.h"

namespace gsys {

ModelShaderHolder::ModelShaderHolder() : mShaders(), mInvalidModelShaderArchive(nullptr) {}

ModelShaderHolder::~ModelShaderHolder() = default;

void ModelShaderHolder::initialize(sead::Heap* heap1, sead::Heap* heap2) {
    mShaders.allocBuffer(0x80, heap1, 8);
    ORUtil::setNodeMeta(this, ORUtil::Category::Appli, ORUtil::Attribute::Setting, heap2);
}

ModelShaderArchive* ModelShaderHolder::addModelShaderArchive(void* data, sead::Heap* heap1,
                                                             sead::Heap* heap2) {
    if (!nn::g3d::ResFile::IsValid(data))
        return nullptr;

    ModelShaderArchive* archive = new (heap1, 8) ModelShaderArchive();
    mShaders.pushBack(archive);

    if (data != nullptr) {
        archive->setBinary(data);
        archive->setup(heap1, heap2);
    }

    return archive;
}

void ModelShaderHolder::setInvalidModelShaderArchive(ModelShaderArchive* archive) {
    mInvalidModelShaderArchive = archive;
}

// NON_MATCHING: the compiler keeps the shader archive pointer live across the name comparison and
// addresses the name string through it, while the original reloads the archive pointer from the
// list and addresses the string relative to the incremented pointer. The looked-up value is the
// same; only the register allocation and the addressing mode differ.
nn::g3d::ResShaderProgram*
ModelShaderHolder::searchModelShader(const sead::SafeStringBase<char>& name,
                                     const sead::SafeStringBase<char>& option) const {
    for (ModelShaderArchive& archive : mShaders) {
        if (name == archive.getName()) {
            // A model shader archive's resource data is laid out like a shading model.
            const auto& shading_model = reinterpret_cast<const nn::g3d::ResShadingModel&>(archive);
            nn::g3d::ResShaderProgram* program = shading_model.FindStaticOption(option);
            if (program != nullptr)
                return program;
        }
    }
    return nullptr;
}

}  // namespace gsys
