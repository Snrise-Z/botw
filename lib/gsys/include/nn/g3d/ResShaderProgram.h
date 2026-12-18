#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_ResShader.h>
#include <nn/gfx/gfx_Types.h>

namespace nn::g3d {

/// Partial model of a g3d shader program resource. Only the interface used by gsys is declared:
/// the sampler and uniform block location tables are stored at 0x00 and 0x08 and the underlying
/// gfx shader variation as a pointer at 0x10.
class ResShaderProgram {
public:
    /// The shader locations of one sampler or uniform block: the vertex, geometry and fragment
    /// stages followed by a word that gsys does not use.
    struct Location {
        s32 mLocation[3];
        s32 mReserved;
    };

    void Load(nn::gfx::CommandBuffer* commandBuffer) const;

    const nn::gfx::ShaderInfo* GetShaderInfo() const {
        return mResShaderVariation->GetResShaderProgram(nn::gfx::ShaderCodeType_Binary)
            ->GetShaderInfo();
    }

    /* 0x00 */ const Location* mSamplerLocations;
    /* 0x08 */ const Location* mUniformBlockLocations;

private:
    /* 0x10 */ const nn::gfx::ResShaderVariation* mResShaderVariation;
    /* 0x18 */ u8 _18[0x30 - 0x18];
};

}  // namespace nn::g3d
