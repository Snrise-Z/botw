#pragma once

#include <basis/seadTypes.h>
#include <common/aglDrawContext.h>
#include <common/aglShaderLocation.h>
#include <nn/g3d/ResShaderProgram.h>
#include <nn/gfx/gfx_ResShaderData-api.nvn.h>
#include <nn/util/util_BinTypes.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResShadingModel;
}

namespace gsys {

class ModelShaderArchive;

/// Extended shader program that keeps track of the shader locations and the shader code of a
/// shading model so that identical programs can be merged.
class G3dResShaderProgramEx {
public:
    G3dResShaderProgramEx();
    ~G3dResShaderProgramEx();

    /// Identifies the compiled code of a shader program by the control and data sections of every
    /// stage that is relevant for model shading.
    class ShaderPtr {
    public:
        void update(const nn::g3d::ResShaderProgram* res);

    private:
        struct Stage {
            nn::util::BinTPtr<const void> mControl;  // 0x00
            nn::util::BinTPtr<const void> mData;     // 0x08
        };

        Stage mStages[3];
    };
    KSYS_CHECK_SIZE_NX150(ShaderPtr, 0x30);

    void destroy(const nn::g3d::ResShaderProgram* res);

    void update(const nn::g3d::ResShadingModel* model, const nn::g3d::ResShaderProgram* res,
                sead::Heap* heap, bool flag);
    void updateLocation_(const nn::g3d::ResShadingModel* model,
                         const nn::g3d::ResShaderProgram* res);
    /// Merges the shader code and locations of \a src into \a dst. Returns true on success.
    bool merge(const nn::g3d::ResShadingModel* model, nn::g3d::ResShaderProgram* dst,
               nn::g3d::ResShaderProgram* src);
    bool isSameUniformBlockLocation(const G3dResShaderProgramEx& other) const;
    void load(agl::DrawContext* drawContext, const nn::g3d::ResShaderProgram* res,
              agl::ShaderOptimizeType optimizeType, bool flag) const;

    /// The sampler location the local light map texture of a draw object is sampled through.
    const agl::ShaderLocation& getLocalLightMapSamplerLocation() const {
        return *reinterpret_cast<const agl::ShaderLocation*>(&mSamplerLocations[0x1e]);
    }
    /// The uniform block location the per-instance data of a draw object is written to.
    const agl::ShaderLocation& getInstanceUniformBlockLocation() const {
        return mUniformBlockLocations[4];
    }

private:
    friend class ModelShaderArchive;

    /* 0x00 */ u64 _00;
    /* 0x08 */ u16 mShaderSize;
    /* 0x0a */ u16 _0a;
    /* 0x0c */ u32 _0c;
    /* 0x10 */ s32 mUniformBlockHash;
    /* 0x14 */ s32 mSamplerHash;
    /* 0x18 */ u32 mSamplerBitmask;
    /* 0x1c */ s32 mSamplerLocations[0x20];
    /* 0x9c */ agl::ShaderLocation mUniformBlockLocations[0xf];
    /* 0xd8 */ u32 mShaderPtrHash;
};
KSYS_CHECK_SIZE_NX150(G3dResShaderProgramEx, 0xe0);

}  // namespace gsys
