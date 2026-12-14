#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResShaderProgram;
}

namespace gsys {

class ModelShaderArchive;

/// Holds the shader archives that are part of an application package and can search them for a
/// shader program.
class ModelShaderHolder : public sead::hostio::Node {
public:
    ModelShaderHolder();
    virtual ~ModelShaderHolder();

    void initialize(sead::Heap* heap, sead::Heap* heap2);
    ModelShaderArchive* addModelShaderArchive(void* binary, sead::Heap* heap, sead::Heap* heap2);
    void setInvalidModelShaderArchive(ModelShaderArchive* archive);

    nn::g3d::ResShaderProgram* searchModelShader(const sead::SafeString& shading_model_name,
                                                 const sead::SafeString& static_option_name) const;

private:
    friend class ApplicationPackage;

    /* 0x08 */ s32 mNumShaderArchives;
    /* 0x0c */ s32 mShaderArchiveCapacity;
    /* 0x10 */ ModelShaderArchive** mShaderArchives;
    /* 0x18 */ ModelShaderArchive* mInvalidModelShaderArchive;
};
static_assert(sizeof(ModelShaderHolder) == 0x20, "ModelShaderHolder size mismatch");

}  // namespace gsys
