#include "gsys/gsysModelSceneDebug.h"

#include <common/aglDrawContext.h>
#include <gfx/seadCamera.h>
#include <math/seadMathCalcCommon.h>

#include "gsys/gsysModelEnum.h"
#include "gsys/gsysModelSceneContext.h"
#include "gsys/gsysShaderContext.h"

namespace gsys {

// NON_MATCHING: the compiler keeps the context pointer in another register for the whole function
// and computes the two words of the visualize mask directly where the shader context call expects
// them, so the two copies the original makes right before the call are gone while one copy appears
// at the start. The values, the operations and the control flow are identical (552 vs 560 bytes).
void ModelSceneDebug::calcGPU(ModelSceneContext* context, const sead::Camera* camera) {
    const u64 visualize_mask = mVisualizeMask;
    if (visualize_mask == 0)
        return;

    u32 mask = static_cast<u32>(visualize_mask);
    if ((mFlags & Flag_VisualizeMaskBit0) != 0)
        mask |= 1;
    else
        mask &= ~1u;

    u32 type_mask = 0;
    switch (mVisualizeRangeType) {
    case 0:
        type_mask = 1 << mVisualizeType;
        break;
    case 1:
        for (u32 i = mVisualizeType; i < 15; ++i)
            type_mask |= 1 << i;
        break;
    case 2:
        for (u32 i = 0; i <= mVisualizeType; ++i)
            type_mask |= 1 << i;
        break;
    case 3:
        type_mask = 0x7fff;
        break;
    }

    s32 min = 0;
    s32 center = 0x1e;
    s32 max = 0x50;
    if ((mask & (1 << 19)) != 0) {
        min = mVisualizeRange19.mMin;
        center = mVisualizeRange19.mCenter;
        max = mVisualizeRange19.mMax;
    } else if ((mask & (1 << 20)) != 0) {
        min = mVisualizeRange20.mMin;
        center = mVisualizeRange20.mCenter;
        max = mVisualizeRange20.mMax;
    } else if ((mask & (1 << 21)) != 0) {
        min = mVisualizeRange21.mMin;
        center = mVisualizeRange21.mCenter;
        max = mVisualizeRange21.mMax;
    } else if ((mask & (1 << 22)) != 0) {
        min = mVisualizeRange22.mMin;
        center = mVisualizeRange22.mCenter;
        max = mVisualizeRange22.mMax;
    }

    const sead::Matrix34f& matrix =
        camera != nullptr ? camera->getMatrix() : sead::Matrix34f::ident;
    context->mShaderContext->calcGpuVisualize(
        mask, static_cast<u32>(visualize_mask >> 32), type_mask, mVisualizeValue,
        static_cast<u32>(sead::Mathi::min(center - 1, min)), static_cast<u32>(center),
        static_cast<u32>(sead::Mathi::max(center + 1, max)), matrix);
}

void ModelSceneDebug::calcDebug(ModelSceneContext* context) {
    context->mShaderAssignVariation = mDebugMode == 2 ? 1 : (mDebugMode == 3 ? 2 : 0);

    context->mForceBlendColor = mForceBlendColor;

    if ((mFlags & Flag_DisableOpaPolygonOffset) != 0)
        context->setPolygonOffset(ModelEnum::PolygonOffsetType::Opa, 0.0f, 0.0f);
    if ((mFlags & Flag_DisableXluPolygonOffset) != 0)
        context->setPolygonOffset(ModelEnum::PolygonOffsetType::Xlu, 0.0f, 0.0f);
    if ((mFlags & Flag_DisableRevPolygonOffset) != 0)
        context->setPolygonOffset(ModelEnum::PolygonOffsetType::Rev, 0.0f, 0.0f);
}

void ModelSceneDebug::drawVisualizeOpa(agl::DrawContext* draw_context,
                                       ModelSceneContext* context) const {
    if (mVisualizeMask == 0)
        return;

    const sead::BitFlag<u32> mask(0x20000030);
    context->drawQueue(draw_context, "Model(Visualize/Opa)", ModelSceneContext::QueueType::Opa,
                       mask, 0, static_cast<ModelEnum::ShaderAssignType>(10),
                       ModelSceneContext::ViewProjType::View, 2, 0xffff);
}

void ModelSceneDebug::drawVisualizeXlu(agl::DrawContext* draw_context,
                                       ModelSceneContext* context) const {
    if (mVisualizeMask == 0)
        return;

    const sead::BitFlag<u32> mask(0x20000220);
    context->drawQueue(draw_context, "Model(Visualize/Xlu)", ModelSceneContext::QueueType::Xlu,
                       mask, 0, static_cast<ModelEnum::ShaderAssignType>(10),
                       ModelSceneContext::ViewProjType::View, 2, 0xffff);
}

bool ModelSceneDebug::isDebugClearColor() const {
    if ((mFlags & Flag_DebugClearColor) != 0)
        return true;

    return static_cast<u32>(mDebugMode - 1) < 2;
}

}  // namespace gsys
