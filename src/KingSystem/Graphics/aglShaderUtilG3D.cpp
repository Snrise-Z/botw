#include <g3d/aglShaderUtilG3D.h>

#include <common/aglSamplerLocation.h>
#include <driver/aglNVNMgr.h>
#include <nvn/nvn_FuncPtrInline.h>

namespace agl::g3d {

// ModelShaderSampler passes the sampler descriptor first and the texture descriptor second.
void ShaderUtilG3D::load(DrawContext* draw_context, const ShaderLocation& location,
                         const u32& sampler_id, const u32& texture_id) {
    const auto handle = nvnDeviceGetTextureHandle(
        driver::GraphicsDriverMgr::instance()->getNVNDevice(), texture_id, sampler_id);
    driver::NVNMgr::instance()->nvnCommandBufferBindTexture(draw_context, handle, location,
                                                            texture_id);
}

// NON_MATCHING: The compiler copies the resolved location directly to the output instead
// of also storing it next to the temporary sampler name on the stack.
void ShaderUtilG3D::search(SamplerLocation* location, const nn::g3d::ResShadingModel* shading_model,
                           const nn::g3d::ResShaderProgram* shader_program,
                           const sead::SafeString& name) {
    ShaderLocation result;
    searchSampler(&result, shading_model, shader_program, name);
    const sead::SafeString sampler_name = name;
    static_cast<ShaderLocation&>(*location) = result;
    location->setName(sampler_name);
}

}  // namespace agl::g3d
