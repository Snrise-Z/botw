#include <lght/aglLightMap.h>

#include <common/aglDrawContext.h>
#include <common/aglShaderProgram.h>
#include <detail/aglShaderHolder.h>
#include <gfx/seadViewport.h>
#include <lght/aglLightMapMgr.h>
#include <math/seadMathCalcCommon.h>
#include <nvn/nvn_FuncPtrInline.h>
#include <utility/aglPrimitiveShape.h>
#include <utility/aglVertexAttributeHolder.h>

namespace agl::lght {

namespace {

constexpr s32 cLightMapProgram = 85;
constexpr s32 cEmptyLightMapProgram = 86;
const sead::Color4f cDisabledColors[] = {sead::Color4f::cBlack, sead::Color4f::cBlack};

const LightMap& getRoot(const LightMap& map) {
    const LightMap* root = &map;
    while (root->mParent)
        root = root->mParent;
    return *root;
}

s32 getMappingType(const LightMap& map) {
    return getRoot(map).mParamMappingType.ref();
}

u32 getMipBlockCount(const LightMap& map) {
    return sead::Mathu::min(map.mMipBlocks.size(), map.mTextureData.getMipLevelNum());
}

void setBlockBuffer(UniformBlock& block, u8 index) {
    block.mViewIndex = index;
    const GPUMemAddrBase addr(block.mMemAddr, block.mViewStride * index * block.mStride);
    block.mGpuAddr = addr.getAlignmentAddress();
}

void flushBlock(const UniformBlock& block) {
    const GPUMemAddrBase addr(block.mMemAddr, block.mViewStride * block.mViewIndex * block.mStride);
    addr.flushCPUCache(block.mSize);
}

void bindBlock(DrawContext* context, const UniformBlock& block,
               const UniformBlockLocation& location) {
    const u64 address = nvnBufferGetAddress(block.getBufferObj()) +
                        block.mViewStride * block.mViewIndex * block.mStride;
    block.setUniform(context, reinterpret_cast<u64>(&address), location, 0, block.mSize);
}

void setScalar(const UniformBlock& block, s32 element, s32 index, f32 value) {
    block.setData_(block.mGpuAddr, element, &value, index, 1);
}

void setScaledColors(const UniformBlock& block, s32 index, const LightMap::EnvObjEx& obj,
                     bool enabled = true) {
    if (!enabled) {
        block.setData_(block.mGpuAddr, 2, cDisabledColors, 2 * index, 2);
        return;
    }

    // setData_ consumes two consecutive vec4s. The cache holds two separate color members.
    const sead::Color4f colors[2] = {obj.mScaledColor0, obj.mScaledColor1};
    block.setData_(block.mGpuAddr, 2, colors, 2 * index, 2);
}

void setLutCoordinates(const LightMap& map, const UniformBlock& block, s32 mip, f32 inv_height) {
    // Only the default and LUT lighting hints use this table, with at most two mip levels.
    const auto lut_index =
        mip == 0 ? &LightMap::EnvObjEx::mLutNameIndex : &LightMap::EnvObjEx::mLutNameMip1Index;
    const s32 count = map.mObjNum;
    for (s32 i = 0; i != count; ++i) {
        const s8 index = s8(map.mEnvObjEx[i].*lut_index);
        setScalar(block, 1, i, inv_height * (static_cast<f32>(index) + 0.5f));
    }
}

void setDirection(const UniformBlock& block, s32 index, const sead::Vector3f& direction) {
    const sead::Vector4f param(direction.x, direction.y, direction.z, 0.0f);
    block.setData_(block.mGpuAddr, 1, &param, index, 1);
}

void copyLightMap(DrawContext* context, const LightMap& src, const LightMap& dst) {
    if (getMappingType(src) != getMappingType(dst))
        return;

    const auto& texture = src.mTextureSampler.getTextureData();
    const s32 faces = getMappingType(dst) == 2 ? 6 : getMappingType(dst) == 0 ? 1 : 2;
    const s32 dst_slice = dst.mSubLightMapIndex * faces;
    const s32 src_slice = src.mSubLightMapIndex * faces;
    for (s32 face = 0; face < faces; ++face) {
        const s32 levels =
            sead::Mathi::min(texture.getMipLevelNum(), dst.mTextureData.getMipLevelNum());
        for (s32 mip = 0; mip < levels; ++mip)
            texture.copyTo(context, &dst.mTextureData, dst_slice + face, mip, src_slice + face,
                           mip);
    }
}

const ShaderProgram* getLightMapProgram(const LightMap& map) {
    const s32 mapping = getMappingType(map);
    if (!map.mObjNum)
        return detail::ShaderHolder::instance()
            ->getShaderProgram(cEmptyLightMapProgram)
            ->getVariation(mapping);

    // Eight object counts per mapping, each with four lighting modes and two HDR settings.
    s32 variation = mapping * (LightMap::cEnvObjMax * 8) + (map.mObjNum - 1) * 8;
    switch (getRoot(map).mParamLightingHint.ref()) {
    case 1:
        variation |= 2;
        break;
    case 2:
        variation |= 6;
        break;
    case 3:
        variation |= 4;
        break;
    }
    if (!map.mParamHdrEnable.ref())
        ++variation;
    return detail::ShaderHolder::instance()
        ->getShaderProgram(cLightMapProgram)
        ->getVariation(variation);
}

}  // namespace

// NON_MATCHING: The mip loop rebases field loads within each block and swaps the count loads.
void LightMap::setCurrentBuffer(s32 buffer_index) {
    const u8 index = u8(buffer_index);
    setBlockBuffer(mRimBlock, index);
    const u32 levels = getMipBlockCount(*this);
    auto* blocks = mMipBlocks.getBufferPtr();
    for (u32 mip = 0; mip != levels; ++mip)
        setBlockBuffer(blocks[mip], index);
    const s32 views = mViews.size();
    auto* view = mViews.getBufferPtr();
    for (s32 i = 0; i != views; ++i)
        setBlockBuffer(view[i].mBlock, index);
}

// NON_MATCHING: Color pairs are staged on the stack and the LUT loops use pointer increments.
void LightMap::updateGPU_() const {
    setScalar(mRimBlock, 0, 0, mParamRimPow.ref());
    setScalar(mRimBlock, 1, 0, mParamRimWidth.ref());
    flushBlock(mRimBlock);

    const u32 mip_count = mTextureData.getMipLevelNum();
    const f32 step = mip_count > 1 ? 1.0f / static_cast<f32>(mip_count - 1) : 0.0f;
    const auto& lut = mMgr->mLUTTexture.mTextureData;
    const u32 height = sead::Mathi::max(lut.getMinHeight_(), lut.getHeight());
    const f32 inv_height = 1.0f / static_cast<f32>(height);
    const s32 levels = getMipBlockCount(*this);
    const auto* blocks = mMipBlocks.getBufferPtr();
    for (s32 mip = 0; mip != levels; ++mip) {
        const auto& block = blocks[mip];
        const s32 count = mObjNum;
        const f32 t = step * static_cast<f32>(mip);
        switch (getRoot(*this).mParamLightingHint.ref()) {
        case 0:
            for (s32 i = 0; i != count; ++i) {
                setScalar(block, 0, i, 1.0f);
                setLutCoordinates(*this, block, mip, inv_height);
                const auto& obj = mEnvObjEx[i];
                setScaledColors(block, i, obj, (obj.mEnableMip & (1u << mip)) != 0);
            }
            break;
        case 1:
            // Interpolate the exponent in log space between the first and last mip levels.
            for (s32 i = 0; i != count; ++i) {
                const auto& obj = mEnvObjEx[i];
                const f32 first = sead::Mathf::log(obj.mPow);
                const f32 last = sead::Mathf::log(obj.mPowMipMax);
                setScalar(block, 0, i, sead::Mathf::exp(first + t * (last - first)));
                setScaledColors(block, i, obj);
            }
            break;
        case 2:
            for (s32 i = 0; i != count; ++i) {
                setScalar(block, 0, i, t * t);
                setScaledColors(block, i, mEnvObjEx[i]);
            }
            break;
        case 3:
            for (s32 i = 0; i != count; ++i) {
                const auto& obj = mEnvObjEx[i];
                setScalar(block, 0, i, obj.mPow);
                setLutCoordinates(*this, block, mip, inv_height);
                setScaledColors(block, i, obj);
            }
            break;
        }
        flushBlock(block);
    }
}

// NON_MATCHING: The direction loops retain float registers instead of copying through integers.
void LightMap::updateViewGPU_(s32 view_index, const sead::Matrix34f& view_mtx) const {
    const auto& block = mViews[view_index].mBlock;
    const s32 count = mObjNum;
    if (getMappingType(*this) == 2) {
        // A cube map keeps its light directions in world space.
        for (s32 i = 0; i != count; ++i) {
            auto direction = mEnvObjEx[i].mDirection;
            direction.normalize();
            setDirection(block, i, direction);
        }
    } else {
        for (s32 i = 0; i != count; ++i) {
            const auto& obj = mEnvObjEx[i];
            sead::Vector3f direction;
            if (obj.mCalcType == 2) {
                direction.set(0.0f, 0.0f, -1.0f);
            } else {
                direction.setRotated(view_mtx, obj.mDirection);
                switch (obj.mCalcType) {
                case 1:
                    direction.z -= 1.0f;
                    [[fallthrough]];
                case 0:
                    direction.normalize();
                    break;
                }
            }
            setDirection(block, i, direction);
        }
    }

    f32 effect = 0.0f;
    if (mParamRimEnable.ref()) {
        sead::Vector3f rim;
        rim.setRotated(view_mtx, mRimDirection);
        const f32 angle = sead::Mathf::clamp(rim.z, 0.0f, 1.0f);
        effect = mParamRimEffect.ref() * ((angle - 1.0f) * mParamRimAngle.ref() + 1.0f);
    }
    const sead::Color4f color(effect * mRimColor.r, effect * mRimColor.g, effect * mRimColor.b,
                              effect * mRimColor.a);
    block.setData_(block.mGpuAddr, 0, &color, 0, 1);
    flushBlock(block);
}

// NON_MATCHING: Lighting hint selection uses fewer branches; cube face tests are folded together.
void LightMap::draw_(DrawContext* draw_context, s32 view_index, const DrawArg& arg) const {
    if (mCopyMapIndex != -1)
        copyLightMap(draw_context, mMgr->mLightMaps[mCopyMapIndex], *this);

    const View& view = mViews[view_index];
    const auto* program = getLightMapProgram(*this);
    arg.mGraphicsContexts[2 * getMappingType(*this) + (mCopyMapIndex != -1)].apply(draw_context);
    program->activate(draw_context, true);
    arg.mNormalMapSamplers[getMappingType(*this)]->activate(
        draw_context, program->getSamplerLocation(1), -1, false);
    arg.mLUTTextureSampler->activate(draw_context, program->getSamplerLocation(0), -1, false);
    bindBlock(draw_context, mRimBlock, program->getUniformBlockLocation(0));
    bindBlock(draw_context, view.mBlock, program->getUniformBlockLocation(1));
    utl::VertexAttributeHolder::instance()->getQuadTriangleAttribute().activate(draw_context);

    // The per-view render buffer is resized for each mip of the same texture.
    auto& buffer = const_cast<RenderBuffer&>(view.mRenderBuffer);
    const s32 mapping = getMappingType(*this);
    for (u32 mip = 0; mip < mTextureData.getMipLevelNum(); ++mip) {
        const f32 size = static_cast<f32>(sead::Mathu::max(mTextureData.getWidth(), 1u) >> mip);
        buffer.setVirtualSize(sead::Vector2f(size, size));
        buffer.setPhysicalArea(0.0f, 0.0f, size, size);
        buffer.getRenderTargetColor(0)->setMipLevel(mip);
        if (mapping == 1 || mapping == 2)
            buffer.getRenderTargetColor(1)->setMipLevel(mip);
        if (mapping == 2) {
            for (s32 face = 2; face < 6; ++face)
                buffer.getRenderTargetColor(face)->setMipLevel(mip);
        }
        buffer.bind(draw_context);
        sead::Viewport viewport(buffer);
        viewport.apply(draw_context, buffer);
        bindBlock(draw_context, mMipBlocks[mip], program->getUniformBlockLocation(2));

        const auto& stream = utl::PrimitiveShape::instance()->getQuadTriangleIdxStream(
            utl::PrimitiveShape::DrawType::Solid);
        const u32 count = stream.getNumIndices();
        if (count == 0)
            continue;
        const auto primitive = stream.getDrawPrimitive();
        NVNcommandBuffer* commands = draw_context->getCommandBuffer()->ToData()->pNvnCommandBuffer;
        const NVNbufferAddress address = nvnBufferGetAddress(stream.getBufferObj());
        nvnCommandBufferDrawElements(commands, primitive,
                                     static_cast<NVNindexType>(stream.getFormat()), count, address);
    }
}

void LightMap::bindLUT_() {
    const s32 count = mObjParam.size();
    for (s32 i = 0; i != count; ++i)
        bindLUT_(i);
}

s32 LightMap::compare(const LightMap* map1, const LightMap* map2) {
    const s32 priority = map1->mParamPriority.ref() - map2->mParamPriority.ref();
    if (priority != 0)
        return priority;
    return map1->mLightMapIndex - map2->mLightMapIndex;
}

}  // namespace agl::lght
