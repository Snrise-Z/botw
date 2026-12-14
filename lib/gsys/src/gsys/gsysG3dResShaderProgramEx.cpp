#include <gsys/gsysG3dResShaderProgramEx.h>

#include <codec/seadHashCRC32.h>
#include <cstring>

#include <nn/g3d/ResShaderProgram.h>
#include <nn/g3d/ResShadingModel.h>

namespace gsys {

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

}  // namespace gsys
