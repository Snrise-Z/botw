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
class ResShadingModel;
}  // namespace nn::g3d

namespace gsys {

class ModelShaderArchive;

/// Holds the model shader archives loaded from the application package.
class ModelShaderHolder : public sead::hostio::Node {
public:
    ModelShaderHolder();
    virtual ~ModelShaderHolder();

    void initialize(sead::Heap* heap, sead::Heap* hio_heap);
    ModelShaderArchive* addModelShaderArchive(void* binary, sead::Heap* heap, sead::Heap* hio_heap);
    void setInvalidModelShaderArchive(ModelShaderArchive* archive);

    nn::g3d::ResShadingModel* searchModelShader(const sead::SafeString& model,
                                                const sead::SafeString& material) const;

private:
    sead::PtrArray<ModelShaderArchive> mShaderArchives;        // 0x08
    ModelShaderArchive* mInvalidModelShaderArchive = nullptr;  // 0x18
};
KSYS_CHECK_SIZE_NX150(ModelShaderHolder, 0x20);

}  // namespace gsys
