#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResShaderArchive;
class ResShadingModel;
}  // namespace nn::g3d

namespace gsys {

/// A shader archive that was added to a gsys::ModelShaderHolder.
class ModelShaderArchive : public sead::IDisposer, public sead::hostio::Node {
public:
    ModelShaderArchive();
    virtual ~ModelShaderArchive();

    void setBinary(void* binary);
    void setup(sead::Heap* heap1, sead::Heap* heap2);

    nn::g3d::ResShadingModel* getModelShader(int index) const;

    const sead::SafeStringBase<char>& getName() const { return mName; }

private:
    void* mBinary;                              // 0x28
    nn::g3d::ResShaderArchive* mShaderArchive;  // 0x30
    s32 _38;                                    // 0x38
    sead::SafeStringBase<char> mName;           // 0x40
    void* _50;                                  // 0x50
};
KSYS_CHECK_SIZE_NX150(ModelShaderArchive, 0x58);

}  // namespace gsys
