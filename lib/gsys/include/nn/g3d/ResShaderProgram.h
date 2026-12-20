#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_ResShader.h>
#include <nn/gfx/gfx_Types.h>

namespace nn::g3d {

/// Partial model of a g3d shader program resource. Only the interface used by the decompiled code
/// is declared: the sampler and uniform block location tables are stored at 0x00 and 0x08, the
/// underlying gfx shader variation at 0x10 and the attribute mask of the vertex shader at 0x20.
class ResShaderProgram {
public:
    /// The vertex attributes of the shading model that the vertex shader of the program reads.
    u32 getAttributeMask() const { return mAttributeMask; }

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

    /// Binds the shader stages of the program to \a command_buffer.
    void Load(nn::gfx::CommandBuffer* command_buffer) const;

    /* 0x00 */ const Location* mSamplerLocations;
    /* 0x08 */ const Location* mUniformBlockLocations;

private:
    /* 0x10 */ const nn::gfx::ResShaderVariation* mResShaderVariation;
    /* 0x18 */ u8 _18[0x8];
    /* 0x20 */ u32 mAttributeMask;
    /* 0x24 */ u8 _24[0x0c];
};

}  // namespace nn::g3d
