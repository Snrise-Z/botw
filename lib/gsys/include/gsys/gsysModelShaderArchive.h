#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <nn/g3d/g3d_ResShaderArchive.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

namespace sead {
class Heap;
}

namespace gsys {
class G3dResMaterialEx;
class G3dResShaderProgramEx;
}  // namespace gsys

namespace nn::g3d {
class ResMaterial;
class ResModel;
class ResShaderProgram;
}  // namespace nn::g3d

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

    /// Looks up the shader program for the given model and material.
    nn::g3d::ResShaderProgram* searchModelShader(const nn::g3d::ResModel* model,
                                                 const nn::g3d::ResMaterial* material) const;

    const sead::SafeString& getName() const { return mName; }

private:
    friend class G3dResMaterialEx;
    friend class ModelShaderVariationKey;

    /// The extended shader programs of a single shading model of the archive.
    struct ShaderProgramCache {
        /* 0x00 */ sead::CriticalSection mCS;
        /* 0x40 */ G3dResShaderProgramEx** mPrograms;
        /* 0x48 */ u32 mFlags;
    };
    static_assert(sizeof(ShaderProgramCache) == 0x50, "ShaderProgramCache size mismatch");

    /* 0x28 */ void* mBinary;
    /* 0x30 */ nn::g3d::ResShaderArchive* mShaderArchive;
    /* 0x38 */ s32 mFlags;
    /* 0x40 */ sead::SafeString mName;
    /* 0x50 */ u32 mProgramCount;
    /* 0x54 */ u32 mProgramSize;
};
static_assert(sizeof(ModelShaderArchive) == 0x58, "ModelShaderArchive size mismatch");

}  // namespace gsys
