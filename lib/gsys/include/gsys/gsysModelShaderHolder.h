#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResShaderProgram;
}

namespace gsys {

class ModelShaderArchive;

/// Holds the shader archives that can be searched for a static shader option.
class ModelShaderHolder : public sead::hostio::Node {
public:
    ModelShaderHolder();
    virtual ~ModelShaderHolder();

    void initialize(sead::Heap* heap1, sead::Heap* heap2);
    ModelShaderArchive* addModelShaderArchive(void* data, sead::Heap* heap1, sead::Heap* heap2);
    void setInvalidModelShaderArchive(ModelShaderArchive* archive);

    const nn::g3d::ResShaderProgram*
    searchModelShader(const sead::SafeStringBase<char>& name,
                      const sead::SafeStringBase<char>& option) const;

private:
    sead::PtrArray<ModelShaderArchive> mShaders;  // 0x08
    ModelShaderArchive* mInvalidShaderArchive;    // 0x18
};
KSYS_CHECK_SIZE_NX150(ModelShaderHolder, 0x20);

}  // namespace gsys
