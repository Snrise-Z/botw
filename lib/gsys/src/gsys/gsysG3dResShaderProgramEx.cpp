#include <gsys/gsysG3dResShaderProgramEx.h>

#include <codec/seadHashCRC32.h>
#include <cstring>

#include <g3d/aglShaderUtilG3D.h>
#include <nn/g3d/g3d_ResShaderProgram.h>
#include <nn/g3d/g3d_ResShadingModel.h>

namespace gsys {

namespace {

const char* const cUniformBlockNames[] = {
    "gsys_invalid",  "gsys_context",       "gsys_skeleton",       "gsys_skeleton_ex",
    "gsys_shape",    "gsys_shape_ex",      "gsys_environment",    "gsys_res_material",
    "gsys_material", "gsys_shader_option", "gsys_scene_material", "gsys_user0",
    "gsys_user1",    "gsys_user2",         "gsys_material_ffl",
};

const char* const cSamplerNames[] = {
    "gsys_depth_shadow",
    "gsys_depth_shadow_cascade",
    "gsys_depth_shadow_half",
    "gsys_depth_shadow_quarter",
    "gsys_static_depth_shadow",
    "gsys_light_prepass",
    "gsys_projection0",
    "gsys_projection1",
    "gsys_gbuffer_albedo",
    "gsys_gbuffer_normal",
    "gsys_gbuffer_emission",
    "gsys_gbuffer_material_id",
    "gsys_gbuffer_shadow",
    "gsys_dynamic_reflection",
    "gsys_local_reflection",
    "gsys_ssao",
    "gsys_sssss",
    "gsys_color_buffer",
    "gsys_depth_buffer",
    "gsys_normalized_linear_depth",
    "gsys_half_normalized_linear_depth",
    "gsys_cube_map",
    "gsys_normal_modify",
    "gsys_user0",
    "gsys_user1",
    "gsys_user2",
    "gsys_user3",
    "gsys_user4",
    "gsys_user5",
    "gsys_depth_shadow",
    "gsys_lightmap_diffuse",
    "gsys_lightmap_specular",
};

}  // namespace

G3dResShaderProgramEx::G3dResShaderProgramEx()
    : _00(0), mShaderSize(0), mUniformBlockHash(-1), mSamplerHash(-1), mSamplerBitmask(0) {
    std::memset(mSamplerLocations, -1, sizeof(mSamplerLocations));
    std::memset(mUniformBlockLocations, -1, sizeof(mUniformBlockLocations));
    mShaderPtrHash = 0;
}

G3dResShaderProgramEx::~G3dResShaderProgramEx() = default;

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

void G3dResShaderProgramEx::destroy(const nn::g3d::ResShaderProgram* res) {}

// NON_MATCHING: the compiler combines the control and data pointer of each stage into a single
// paired load and store while the original moves them one at a time. The addresses, the hashed
// bytes and the call are identical.
void G3dResShaderProgramEx::update(const nn::g3d::ResShadingModel* model,
                                   const nn::g3d::ResShaderProgram* res, sead::Heap* heap,
                                   bool flag) {
    ShaderPtr shader_ptr;
    shader_ptr.update(res);
    mShaderPtrHash = sead::HashCRC32::calcHash(&shader_ptr, sizeof(shader_ptr));
    updateLocation_(model, res);
}

// NON_MATCHING: the compiler replaces both search loops with advancing pointers and widens the
// sampler bitmask loop's index to 64 bits instead of recomputing each element address from a
// 32-bit index. The lookups, the hashed bytes and the bitmask are the same.
void G3dResShaderProgramEx::updateLocation_(const nn::g3d::ResShadingModel* model,
                                            const nn::g3d::ResShaderProgram* res) {
    for (s32 i = 0; i < 0xf; ++i)
        agl::g3d::ShaderUtilG3D::searchUniformBlock(&mUniformBlockLocations[i], model, res,
                                                    cUniformBlockNames[i]);

    for (s32 i = 0; i < 0x20; ++i)
        agl::g3d::ShaderUtilG3D::searchSampler(&mSamplerLocations[i], model, res, cSamplerNames[i]);

    mSamplerHash = sead::HashCRC32::calcHash(mSamplerLocations, sizeof(mSamplerLocations));
    mUniformBlockHash =
        sead::HashCRC32::calcHash(mUniformBlockLocations, sizeof(mUniformBlockLocations));

    u32 sampler_bitmask = 0;
#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 0x20; ++i) {
        if (mSamplerLocations[i].isValid())
            sampler_bitmask |= 1 << i;
    }
    mSamplerBitmask = sampler_bitmask;
}

// NON_MATCHING: this build shares the failure return across every comparison and duplicates the
// success return, the original does the opposite. The compared columns, the order and the result
// are the same.
bool G3dResShaderProgramEx::merge(const nn::g3d::ResShadingModel* model,
                                  nn::g3d::ResShaderProgram* dst, nn::g3d::ResShaderProgram* src) {
    const nn::g3d::ResShaderProgram::Location* dst_ub = dst->mUniformBlockLocations;
    const nn::g3d::ResShaderProgram::Location* src_ub = src->mUniformBlockLocations;

    for (s32 j = 0; j < 3; ++j) {
        if (model->mUniformBlockNum != 0) {
            for (s32 i = 0; i < model->mUniformBlockNum; ++i) {
                if (dst_ub[i].mLocation[j] != src_ub[i].mLocation[j])
                    return false;
            }
        }

        if (model->mSamplerNum != 0) {
            for (s32 i = 0; i < model->mSamplerNum; ++i) {
                if (dst->mSamplerLocations[i].mLocation[j] !=
                    src->mSamplerLocations[i].mLocation[j])
                    return false;
            }
        }
    }

    return true;
}

// NON_MATCHING: this build walks both arrays with pointers while the original recomputes the
// element address inside the loop. The compared words and the result are the same.
bool G3dResShaderProgramEx::isSameUniformBlockLocation(const G3dResShaderProgramEx& other) const {
#pragma clang loop unroll(disable)
    for (s32 i = 0; i < 0xf; ++i) {
        if (std::memcmp(&mUniformBlockLocations[i], &other.mUniformBlockLocations[i],
                        sizeof(agl::ShaderLocation)) != 0)
            return false;
    }

    return true;
}

// NON_MATCHING: the compiler folds the extraction of the stored shader mode into the comparison
// and swaps the two operands of the comparison; the compared values and the calls are identical.
void G3dResShaderProgramEx::load(agl::DrawContext* draw_context,
                                 const nn::g3d::ResShaderProgram* res,
                                 agl::ShaderOptimizeType optimize_type, bool flag) const {
    const agl::ShaderMode mode = static_cast<agl::ShaderMode>(mShaderSize >> 14);
    if (draw_context->getShaderMode() != mode ||
        draw_context->getShaderOptimizeType() != optimize_type)
        draw_context->changeShaderMode(mode, optimize_type);

    res->Load(draw_context->getCommandBuffer());
}

}  // namespace gsys
