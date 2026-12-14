#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <nn/g3d/ResShaderArchive.h>
#include <prim/seadSafeString.h>

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResShaderProgram;
}

namespace gsys {

/// Wrapper around a shader archive (.bfsha) that can be searched for shading models and shader
/// programs.
class ModelShaderArchive : public sead::IDisposer, public sead::hostio::Node {
public:
    ModelShaderArchive();
    virtual ~ModelShaderArchive();

    void setBinary(void* binary);
    void setup(sead::Heap* heap, sead::Heap* heap2);

    nn::g3d::ResShaderProgram* getModelShader(int index) const;

    const sead::SafeString& getName() const { return mName; }

private:
    /* 0x28 */ void* mBinary;
    /* 0x30 */ nn::g3d::ResShaderArchive* mShaderArchive;
    /* 0x38 */ s32 _38;
    /* 0x40 */ sead::SafeString mName;
    /* 0x50 */ void* _50;
};
static_assert(sizeof(ModelShaderArchive) == 0x58, "ModelShaderArchive size mismatch");

}  // namespace gsys
