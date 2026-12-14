#pragma once

#include <basis/seadTypes.h>
#include <nn/gfx/gfx_ResShader.h>

namespace nn::g3d {

/// Partial model of a g3d shader program resource. Only the interface used by gsys is declared:
/// the underlying gfx shader variation is stored as a pointer at 0x10.
class ResShaderProgram {
public:
    const nn::gfx::ShaderInfo* GetShaderInfo() const {
        return mResShaderVariation->GetResShaderProgram(nn::gfx::ShaderCodeType_Binary)
            ->GetShaderInfo();
    }

private:
    u8 _00[0x10];
    const nn::gfx::ResShaderVariation* mResShaderVariation;  // 0x10
    u8 _18[0x30 - 0x18];                                     // 0x18
};

}  // namespace nn::g3d
