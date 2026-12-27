#include "gsys/gsysModelRenderCache.h"

#include <common/aglDrawContext.h>
#include <nvn/nvn_FuncPtrInline.h>

#include "KingSystem/Graphics/aglOcclusionQuery.h"
#include "gsys/gsysModelEnum.h"
#include "gsys/gsysModelRenderContext.h"
#include "gsys/gsysModelRenderState.h"
#include "gsys/gsysModelRenderUnitSortNode.h"
#include "gsys/gsysShaderContext.h"

namespace gsys {

void ModelRenderCache::setBlendMask(u32 mask) {
    mBlendMask = u8(mask);
}

void ModelRenderCache::setChannelMask(u32 mask) {
    mChannelMask = mask;
}

ModelRenderCache::~ModelRenderCache() {
    loadOcclusionQuery(nullptr);
}

// NON_MATCHING: the view bit test masks the shift count explicitly rather than relying on the
// 32-bit shift and masking the result again after the AND with the 16-bit validity mask.
void ModelRenderCache::loadOcclusionQuery(const agl::cull::OcclusionQuery* query) {
    if (mOcclusionQuery == query)
        return;

    if (mOcclusionQuery) {
        NVNcommandBuffer* commands = mDrawContext->getCommandBuffer()->ToData()->pNvnCommandBuffer;
        nvnCommandBufferSetRenderEnable(commands, 1);
    }
    if (query) {
        if (query->mValidMask & (1u << (mViewIndex & 31))) {
            constexpr u32 cQuerySlotSize = 0x20;
            NVNcommandBuffer* commands =
                mDrawContext->getCommandBuffer()->ToData()->pNvnCommandBuffer;
            const NVNbufferAddress address =
                nvnBufferGetAddress(&query->getBufferObj()) + query->mCounterIndex * cQuerySlotSize;
            nvnCommandBufferSetRenderEnableConditional(
                commands, NVN_CONDITIONAL_RENDER_MODE_RENDER_IF_NOT_EQUAL, address);
        } else {
            query = nullptr;
        }
    }
    mOcclusionQuery = query;
}

void ModelRenderCache::setPassViewProjIndex(int index) {
    if (mPassViewProjIndex != index) {
        mPassViewProjIndex = u8(index);
        mContextRenderUBO = mContext->mShaderContext->getContextRenderUBO(mPassViewProjIndex);
        mUniformBlockHash = -1;
    }
}

void ModelRenderCache::setForceBlendColor(const sead::Color4f& color) {
    mForceBlendColor.r = color.r * color.a;
    mForceBlendColor.g = color.g * color.a;
    mForceBlendColor.b = color.b * color.a;
    mForceBlendColor.a = color.a;
}

// NON_MATCHING: the polygon mode switch becomes two comparisons rather than a packed lookup.
// Both faces still use fill for the default and for the combination of the line and point bits.
void ModelRenderCache::setGraphicsContextToPolygonCtrl(sead::GraphicsContext* context,
                                                       u32 polygon_ctrl) {
    context->setPolygonOffsetEnable((polygon_ctrl & 4) != 0);

    const bool reverse = (polygon_ctrl & 8) != 0;
    NVNface cull;
    switch (static_cast<ModelRenderState::FaceType>(polygon_ctrl & 3)) {
    case ModelRenderState::FaceType::Back:
        cull = reverse ? NVN_FACE_BACK : NVN_FACE_FRONT;
        break;
    case ModelRenderState::FaceType::Front:
        cull = reverse ? NVN_FACE_FRONT : NVN_FACE_BACK;
        break;
    case ModelRenderState::FaceType::Both:
        cull = NVN_FACE_NONE;
        break;
    case ModelRenderState::FaceType::None:
        cull = NVN_FACE_FRONT_AND_BACK;
        break;
    }
    context->setCullingMode(static_cast<sead::Graphics::CullingMode>(cull));

    auto mode = NVN_POLYGON_MODE_FILL;
    switch (polygon_ctrl & 0x30) {
    case 0x10:
        mode = NVN_POLYGON_MODE_LINE;
        break;
    case 0x20:
        mode = NVN_POLYGON_MODE_POINT;
        break;
    }
    const auto polygon_mode = static_cast<sead::Graphics::PolygonMode>(mode);
    context->setPolygonMode(polygon_mode, polygon_mode);
}

// NON_MATCHING: the compiler turns the material mode switch into packed bit tests and combines
// both render flag changes into one store. The callback still sees both changes before the
// polygon offset is selected, with the variation check now preceding the reverse offset test.
void ModelRenderCache::setRenderStateBit(u32 bit) {
    mRenderStateBit = u8(bit);
    const bool drawn = !(mPassFlags & PassFlag_IgnoreDrawn) &&
                       (bit & ModelRenderUnitSortNode::RenderStateFlag_Drawn);
    using Mode = ModelRenderState::Mode;
    const auto mode = static_cast<Mode>(bit & 7);
    bool blend = false;
    bool depth_write = true;
    bool use_material_state = true;
    switch (mode) {
    case Mode::Opaque:
    case Mode::Mask:
        use_material_state = false;
        break;
    case Mode::Translucent:
    case Mode::TranslucentSeal:
    case Mode::TranslucentXlu:
    case Mode::Custom:
        blend = true;
        depth_write = false;
        break;
    }

    if (use_material_state && !(mPassFlags & PassFlag_IgnoreMaterialState))
        mRenderFlags |= Flag_UseMaterialRenderState;
    else
        mRenderFlags &= ~Flag_UseMaterialRenderState;
    if (mPassFlags & (PassFlag_ForceDepthWrite | PassFlag_DisableDepthWrite))
        mRenderFlags &= ~Flag_UseMaterialDepth;
    else
        mRenderFlags |= Flag_UseMaterialDepth;

    auto depth_func = drawn ? NVN_DEPTH_FUNC_EQUAL : NVN_DEPTH_FUNC_LEQUAL;
    switch (static_cast<ModelEnum::ShaderAssignType>(mShaderAssignType)) {
    case ModelEnum::ShaderAssignType::DepthSilhouette:
        blend = true;
        depth_write = false;
        depth_func = NVN_DEPTH_FUNC_NOTEQUAL;
        break;
    case ModelEnum::ShaderAssignType::Dilate:
        blend = false;
        depth_write = true;
        depth_func = NVN_DEPTH_FUNC_LEQUAL;
        break;
    default:
        if (drawn)
            depth_write = false;
        break;
    }

    // The depth test depends on the current colour mask, not the one about to be installed.
    if (!mGraphicsContext.getColorMask())
        depth_func = NVN_DEPTH_FUNC_LESS;
    if (mPassFlags & PassFlag_ForceDepthWrite)
        depth_write = true;
    if (mPassFlags & PassFlag_DisableDepthWrite)
        depth_write = false;
    if ((mRenderFlags & Flag_ForceBlend) || (mPassFlags & 0x600))
        blend = true;

    mGraphicsContext.setDepthTestEnable(true);
    mGraphicsContext.setDepthWriteEnable(depth_write);
    mGraphicsContext.setDepthFunc(static_cast<sead::Graphics::DepthFunc>(depth_func));
    mGraphicsContext.setBlendEnableMask(blend ? mBlendMask : 0);
    mGraphicsContext.setBlendConstantColor(mForceBlendColor);
    mGraphicsContext.setColorMask(mChannelMask);
    mGraphicsContext.setAlphaTestFunc(
        static_cast<sead::Graphics::AlphaFunc>(NVN_ALPHA_FUNC_GREATER), 0.5f);
    mGraphicsContext.setDepthClampEnable((mPassFlags & PassFlag_DepthClamp) != 0);
    mGraphicsContext.setAlphaTestEnable(false);

    if (mContext->mCallback) {
        ModelRenderContext::CallbackArg arg(
            ModelRenderContext::CallbackArg::Timing::RenderStateChange);
        arg.mPassIndex = mPassIndex;
        arg.mCache = this;
        arg.mGraphicsContext = &mGraphicsContext;
        mContext->mCallback(arg);
    }

    int index = 0;
    if (mShaderAssignType == u8(ModelEnum::ShaderAssignType::DepthShadow)) {
        // The last four polygon offsets are reserved for the depth shadow cascades.
        index = 4 + mContext->mDepthShadowCascadeIndex;
    } else if (mShaderVariation != 1) {
        if (bit & 0x40)
            index = int(ModelEnum::PolygonOffsetType::Rev);
        else if (mode <= Mode::Mask)
            index = int(ModelEnum::PolygonOffsetType::Opa);
        else
            index = int(ModelEnum::PolygonOffsetType::Xlu);
    }
    if (mPolygonOffsetIndex != index) {
        const auto& offset = mContext->mPolygonOffsets[index];
        mGraphicsContext.setPolygonOffset(offset.mFactor, offset.mUnits, 0.0f);
        mPolygonOffsetIndex = u8(index);
    }
    if (!(mPassFlags & PassFlag_SkipApply))
        mGraphicsContext.apply(mDrawContext);
}

}  // namespace gsys
