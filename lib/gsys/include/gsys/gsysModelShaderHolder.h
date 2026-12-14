#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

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

    void initialize(sead::Heap* heap1, sead::Heap* heap2);
    ModelShaderArchive* addModelShaderArchive(void* data, sead::Heap* heap1, sead::Heap* heap2);
    void setInvalidModelShaderArchive(ModelShaderArchive* archive);

    nn::g3d::ResShaderProgram* searchModelShader(const sead::SafeStringBase<char>& name,
                                                 const sead::SafeStringBase<char>& option) const;

private:
    friend class ApplicationPackage;

    sead::PtrArray<ModelShaderArchive> mShaders;     // 0x08
    ModelShaderArchive* mInvalidModelShaderArchive;  // 0x18
};
KSYS_CHECK_SIZE_NX150(ModelShaderHolder, 0x20);

}  // namespace gsys
