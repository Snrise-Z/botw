#include <gsys/gsysG3dResShaderProgramEx.h>

namespace gsys {

void G3dResShaderProgramEx::ShaderPtr::update(const nn::g3d::ResShaderProgram* res) {
    const nn::gfx::ShaderInfo* info = res->GetShaderInfo();

    const nn::gfx::NvnShaderCode* vertexCode = static_cast<const nn::gfx::NvnShaderCode*>(
        info->GetShaderCodePtr(nn::gfx::ShaderStage_Vertex));
    const nn::gfx::NvnShaderCode* pixelCode = static_cast<const nn::gfx::NvnShaderCode*>(
        info->GetShaderCodePtr(nn::gfx::ShaderStage_Pixel));
    const nn::gfx::NvnShaderCode* geometryCode = static_cast<const nn::gfx::NvnShaderCode*>(
        info->GetShaderCodePtr(nn::gfx::ShaderStage_Geometry));

    if (vertexCode) {
        mStages[0].mControl = vertexCode->pControl;
        mStages[0].mData = vertexCode->pData;
    } else {
        mStages[0].mControl.Clear();
        mStages[0].mData.Clear();
    }

    if (pixelCode) {
        mStages[1].mControl = pixelCode->pControl;
        mStages[1].mData = pixelCode->pData;
    } else {
        mStages[1].mControl.Clear();
        mStages[1].mData.Clear();
    }

    if (geometryCode) {
        mStages[2].mControl = geometryCode->pControl;
        mStages[2].mData = geometryCode->pData;
    } else {
        mStages[2].mControl.Clear();
        mStages[2].mData.Clear();
    }
}

}  // namespace gsys
