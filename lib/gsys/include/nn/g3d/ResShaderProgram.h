#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_ResShader.h>

namespace nn::g3d {

class ResShadingModel;

/// Partial model of a g3d shader program resource. Only the interface used by the decompiled code
/// is declared: the sampler and uniform block location tables are stored at 0x00 and 0x08, the
/// underlying gfx shader variation at 0x10 and the shading model the program belongs to at 0x18.
class ResShaderProgram {
public:
    /// The shader locations of one sampler or uniform block: the vertex, geometry and fragment
    /// stages followed by a word that gsys does not use.
    struct Location {
        s32 mLocation[3];
        s32 mReserved;
    };

    const nn::gfx::ShaderInfo* GetShaderInfo() const {
        return mResShaderVariation->GetResShaderProgram(nn::gfx::ShaderCodeType_Binary)
            ->GetShaderInfo();
    }

    /* 0x00 */ const Location* mSamplerLocations;
    /* 0x08 */ const Location* mUniformBlockLocations;

    /* 0x10 */ const nn::gfx::ResShaderVariation* mResShaderVariation;
    /// The shading model of the shader program.
    /* 0x18 */ const ResShadingModel* mResShadingModel;
    /// The vertex attributes of the shading model that the program's vertex shader reads.
    /* 0x20 */ u32 mAttributeMask;
    /// The shader stages the program provides.
    /* 0x24 */ u16 mFlags;
    /* 0x26 */ u8 _26[0x30 - 0x26];
};

}  // namespace nn::g3d
