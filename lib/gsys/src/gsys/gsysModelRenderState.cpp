#include "gsys/gsysModelRenderState.h"

#include <gfx/seadGraphics.h>
#include <gfx/seadGraphicsContext.h>
#include <math/seadMathCalcCommon.h>
#include <nn/g3d/g3d_ResMaterial.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringUtil.h>

#include "gsys/gsysG3dResMaterialEx.h"
#include "gsys/gsysIModelResourceCallback.h"
#include "gsys/gsysModelEnum.h"
#include "gsys/gsysModelSharedResource.h"
#include "gsys/gsysResMaterialParamArea.h"

namespace gsys {

ModelRenderState::ModelRenderState()
    : mMode(Mode::Opaque), mRenderStateMode(Mode::Opaque),
      mDisplayFace(static_cast<u8>(FaceType::Front)), mPriorityHintType(0), mPriority(0),
      mPassType(0), mRenderInfoBoolFlags(0) {}

ModelRenderState::~ModelRenderState() = default;

namespace {

const char* const cDepthTestFuncNames[] = {
    "never", "less", "equal", "lequal", "greater", "nequal", "gequal", "always",
};
const u8 cDepthTestFuncValues[] = {1, 2, 3, 4, 5, 6, 7, 8, 1};

const char* const cBlendFactorNames[] = {
    "zero",
    "one",
    "src_color",
    "one_minus_src_color",
    "dst_color",
    "one_minus_dst_color",
    "src_alpha",
    "one_minus_src_alpha",
    "dst_alpha",
    "one_minus_dst_alpha",
    "const_color",
    "one_minus_const_color",
    "const_alpha",
    "one_minus_const_alpha",
    "src_alpha_saturate",
    "src1_color",
    "one_minus_src1_color",
    "src1_alpha",
    "one_minus_src1_alpha",
};
const u8 cBlendFactorValues[] = {1, 2, 3, 4, 9, 10, 5, 6, 7, 8, 97, 98, 99, 100, 11, 3, 4, 5, 6, 1};

const char* const cBlendEquationNames[] = {"add", "src_minus_dst", "dst_minus_src", "min", "max"};
const u32 cBlendEquationValues[] = {1, 2, 3, 4, 5, 0xfedcb12c};

/// Returns the first entry of \a names that equals \a value, or \a count if there is none.
s32 findNameIndex(const sead::SafeString& value, const char* const* names, s32 count) {
    for (s32 i = 0; i < count; ++i) {
        if (value.isEqual(names[i]))
            return i;
    }
    return count;
}

const nn::g3d::ResRenderInfo* findRenderInfo(const nn::g3d::ResMaterial* material,
                                             const sead::SafeString& name) {
    return material->FindRenderInfo(name.cstr());
}

/// Returns the value of \a info as a string, or the empty string if it has no value.
sead::SafeString getRenderInfoValue(const nn::g3d::ResRenderInfo* info) {
    if (info == nullptr || info->valueCount == 0)
        return sead::SafeString::cEmptyString;

    return sead::SafeString(info->pValues.Get()[0].Get()->GetData());
}

/// Returns the value at \a index of \a info as a string, or the empty string.
sead::SafeString getRenderInfoValueAt(const nn::g3d::ResRenderInfo* info, s32 index) {
    if (info == nullptr || index >= info->valueCount)
        return sead::SafeString::cEmptyString;

    return sead::SafeString(info->pValues.Get()[index].Get()->GetData());
}

}  // namespace

// NON_MATCHING: every load, store, branch and call matches the original, but clang keeps the
// material, the callback and the working values in different callee-saved registers and lays out
// the stack frame differently (it also re-materialises the empty string constant in a couple of
// places), so registers and stack slots do not line up.
void ModelRenderState::update(G3dResMaterialEx* material, IModelResourceCallback* callback) {
    nn::g3d::ResMaterial* res_material = material->getResMaterial();

    // The render info booleans select which kinds of shadows, cube maps and reflection probes the
    // material is rendered with.
    for (s32 i = 0; i < 9; ++i) {
        const auto type = static_cast<ModelEnum::RenderInfoBool>(i);
        const nn::g3d::ResRenderInfo* info =
            findRenderInfo(res_material, ModelSharedResource::getRenderInfoBoolName(type));

        bool enabled = false;
        if (info != nullptr && info->valueCount != 0)
            enabled = ModelSharedResource::isRenderInfoBoolEnabled(getRenderInfoValue(info));

        const u32 bit = 1u << i;
        if (enabled)
            mRenderInfoBoolFlags |= bit;
        else
            mRenderInfoBoolFlags &= ~bit;
    }

    // The priority hint and the priority are used to sort the material in the render queue.
    {
        const nn::g3d::ResRenderInfo* info =
            findRenderInfo(res_material, ModelSharedResource::getRenderInfoPriorityHintName());
        if (info != nullptr && info->valueCount != 0)
            mPriorityHintType =
                static_cast<u8>(ModelSharedResource::getPriorityHintType(getRenderInfoValue(info)));
        else
            mPriorityHintType = static_cast<u8>(ModelEnum::PriorityHintType::None);
    }
    {
        const nn::g3d::ResRenderInfo* info =
            findRenderInfo(res_material, ModelSharedResource::getRenderInfoPriorityName());
        if (info != nullptr && info->valueCount != 0)
            mPriority = static_cast<u8>(*reinterpret_cast<const u32*>(info->pValues.Get()));
        else
            mPriority = 0;
    }

    // The render state mode. An unrecognised mode skips the rest of the render state setup and
    // only feeds the pass handling, so the match is tracked separately.
    Mode mode = Mode::Opaque;
    bool mode_matched = false;
    {
        const sead::SafeString value = getRenderInfoValue(
            findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                             ModelEnum::RenderInfoState::RenderStateMode)));

        if (value.isEqual(
                ModelSharedResource::getRenderStateModeName(ModelEnum::RenderStateMode::Opaque))) {
            mode = Mode::Opaque;
            mode_matched = true;
        } else if (value.isEqual(ModelSharedResource::getRenderStateModeName(
                       ModelEnum::RenderStateMode::Mask))) {
            mode = Mode::Mask;
            mode_matched = true;
        } else if (value.isEqual(ModelSharedResource::getRenderStateModeName(
                       ModelEnum::RenderStateMode::Translucent))) {
            mode = Mode::Translucent;
            mode_matched = true;
        } else if (value.isEqual(ModelSharedResource::getRenderStateModeName(
                       ModelEnum::RenderStateMode::Custom))) {
            mode = Mode::Custom;
            mode_matched = true;
        }
    }

    if (mode_matched) {
        // The faces the material is drawn for.
        {
            const sead::SafeString value = getRenderInfoValue(findRenderInfo(
                res_material, ModelSharedResource::getRenderInfoStateName(
                                  ModelEnum::RenderInfoState::RenderStateDisplayFace)));

            FaceType face = FaceType::Back;
            if (value.isEqual(
                    ModelSharedResource::getDisplayFaceTypeName(ModelEnum::DisplayFaceType::Both)))
                face = FaceType::Both;
            else if (value.isEqual(ModelSharedResource::getDisplayFaceTypeName(
                         ModelEnum::DisplayFaceType::Front)))
                face = FaceType::Front;
            else if (value.isEqual(ModelSharedResource::getDisplayFaceTypeName(
                         ModelEnum::DisplayFaceType::Back)))
                face = FaceType::Back;
            else if (value.isEqual(ModelSharedResource::getDisplayFaceTypeName(
                         ModelEnum::DisplayFaceType::None)))
                face = FaceType::None;
            mDisplayFace = static_cast<u8>(face);
        }

        // The blend mode selects whether blending is enabled at all.
        {
            const sead::SafeString value = getRenderInfoValue(findRenderInfo(
                res_material, ModelSharedResource::getRenderInfoStateName(
                                  ModelEnum::RenderInfoState::RenderStateBlendMode)));
            const bool no_blend =
                value.isEqual(ModelSharedResource::getBlendModeName(ModelEnum::BlendMode::None));
            mGraphicsContext.setBlendEnableMask(no_blend ? 0u : 0xffffffffu);
        }

        // Depth test and write.
        mGraphicsContext.setDepthTestEnable(
            getRenderInfoValue(
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::DepthTestEnable)))
                .isEqual("true"));
        mGraphicsContext.setDepthWriteEnable(
            getRenderInfoValue(
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::DepthTestWrite)))
                .isEqual("true"));

        // Depth test function.
        {
            const sead::SafeString value = getRenderInfoValue(
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::DepthTestFunc)));
            const s32 index = findNameIndex(value, cDepthTestFuncNames, 8);
            mGraphicsContext.setDepthFunc(
                static_cast<sead::Graphics::DepthFunc>(cDepthTestFuncValues[index]));
        }

        // Alpha test.
        mGraphicsContext.setAlphaTestEnable(
            getRenderInfoValue(
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::AlphaTestEnable)))
                .isEqual("true"));
        sead::Graphics::AlphaFunc alpha_test_func;
        {
            const sead::SafeString value = getRenderInfoValue(
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::AlphaTestFunc)));
            const s32 index = findNameIndex(value, cDepthTestFuncNames, 8);
            alpha_test_func = static_cast<sead::Graphics::AlphaFunc>(cDepthTestFuncValues[index]);
        }
        {
            const nn::g3d::ResRenderInfo* info =
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::AlphaTestValue));

            f32 alpha_test_value = 0.0f;
            if (info != nullptr && info->valueCount != 0 && info->pValues.Get() != nullptr)
                alpha_test_value = *reinterpret_cast<const f32*>(info->pValues.Get());

            const char* const name = "gsys_alpha_test_ref_value";
            ResMaterialParamArea* params = reinterpret_cast<ResMaterialParamArea*>(res_material);
            nn::util::ResDic* dic = params->pDic;
            if (dic != nullptr) {
                const s32 index = dic->FindIndex(name);
                if (index != nn::util::ResDic::Npos) {
                    const s32 entry_offset = 16 * index;
                    const u16 value_index = *reinterpret_cast<const u16*>(params->pEntryTable +
                                                                          2 * entry_offset + 0x12);
                    *reinterpret_cast<f32*>(params->pValues + value_index) = alpha_test_value;
                }
            }
            mGraphicsContext.setAlphaTestFunc(alpha_test_func, alpha_test_value);
        }

        // The constant color used when the material blends with a constant.
        {
            sead::Color4f color;
            f32* color_data = reinterpret_cast<f32*>(&color);
            const nn::g3d::ResRenderInfo* info =
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::ColorBlendConstColor));
            if (info != nullptr && info->valueCount != 0) {
                for (s32 i = 0; i < info->valueCount; ++i) {
                    if (info->type == 1) {
                        if (info->pValues.Get() != nullptr)
                            color_data[i] = *reinterpret_cast<const f32*>(info->pValues.Get());
                    } else if (info->type == 2) {
                        sead::StringUtil::tryParseF32(&color_data[i],
                                                      getRenderInfoValueAt(info, i));
                    }
                }
            }
            mGraphicsContext.setBlendConstantColor(color);
        }

        // The blend factors and equations of every render target.
        for (s32 i = 0; i < 8; ++i) {
            const sead::SafeString src_color_value = getRenderInfoValue(findRenderInfo(
                res_material, ModelSharedResource::getRenderInfoStateName(
                                  ModelEnum::RenderInfoState::ColorBlendRgbSrcFunc)));
            const sead::SafeString dst_color_value = getRenderInfoValue(findRenderInfo(
                res_material, ModelSharedResource::getRenderInfoStateName(
                                  ModelEnum::RenderInfoState::ColorBlendRgbDstFunc)));
            const sead::SafeString src_alpha_value = getRenderInfoValue(findRenderInfo(
                res_material, ModelSharedResource::getRenderInfoStateName(
                                  ModelEnum::RenderInfoState::ColorBlendAlphaSrcFunc)));
            const sead::SafeString dst_alpha_value = getRenderInfoValue(findRenderInfo(
                res_material, ModelSharedResource::getRenderInfoStateName(
                                  ModelEnum::RenderInfoState::ColorBlendAlphaDstFunc)));

            const sead::Graphics::BlendFactor src_color = static_cast<sead::Graphics::BlendFactor>(
                cBlendFactorValues[findNameIndex(src_color_value, cBlendFactorNames, 19)]);
            const sead::Graphics::BlendFactor dst_color = static_cast<sead::Graphics::BlendFactor>(
                cBlendFactorValues[findNameIndex(dst_color_value, cBlendFactorNames, 19)]);
            const sead::Graphics::BlendFactor src_alpha = static_cast<sead::Graphics::BlendFactor>(
                cBlendFactorValues[findNameIndex(src_alpha_value, cBlendFactorNames, 19)]);
            const sead::Graphics::BlendFactor dst_alpha = static_cast<sead::Graphics::BlendFactor>(
                cBlendFactorValues[findNameIndex(dst_alpha_value, cBlendFactorNames, 19)]);

            mGraphicsContext.setBlendFactorSeparate(i, src_color, dst_color, src_alpha, dst_alpha);

            const sead::SafeString color_op_value = getRenderInfoValue(
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::ColorBlendRgbOp)));
            const sead::SafeString alpha_op_value = getRenderInfoValue(
                findRenderInfo(res_material, ModelSharedResource::getRenderInfoStateName(
                                                 ModelEnum::RenderInfoState::ColorBlendAlphaOp)));

            mGraphicsContext.setBlendEquationSeparate(
                i,
                static_cast<sead::Graphics::BlendEquation>(
                    cBlendEquationValues[findNameIndex(color_op_value, cBlendEquationNames, 5)]),
                static_cast<sead::Graphics::BlendEquation>(
                    cBlendEquationValues[findNameIndex(alpha_op_value, cBlendEquationNames, 5)]));
        }
    }

    // The pass the material belongs to. The pass also overrides the render state mode and sets
    // flags on the material.
    {
        mRenderStateMode = mode;
        mPassType = static_cast<u8>(ModelEnum::PassType::NoSetting);

        const sead::SafeString value = getRenderInfoValue(
            findRenderInfo(res_material, ModelSharedResource::getRenderInfoPassName()));
        if (value.isEqual(ModelSharedResource::getPassTypeName(ModelEnum::PassType::Seal))) {
            if (mode == Mode::Custom || mode == Mode::Translucent)
                mode = Mode::TranslucentSeal;
            mDisplayFace |= 4;
            mPassType = static_cast<u8>(ModelEnum::PassType::Seal);
        } else if (value.isEqual(
                       ModelSharedResource::getPassTypeName(ModelEnum::PassType::XluWater))) {
            if (mode == Mode::Custom || mode == Mode::Translucent)
                mode = Mode::TranslucentXlu;
            mPassType = static_cast<u8>(ModelEnum::PassType::XluWater);
        } else if (value.isEqual(
                       ModelSharedResource::getPassTypeName(ModelEnum::PassType::ReducedBuffer))) {
            if (mode == Mode::Custom || mode == Mode::Translucent)
                material->setFlags(material->getFlags() | 0x80);
            mPassType = static_cast<u8>(ModelEnum::PassType::ReducedBuffer);
        } else if (mode == Mode::Custom) {
            if (mGraphicsContext.getDepthWriteEnable())
                material->setFlags(material->getFlags() | 0x100);
        }
        mMode = mode;
    }

    if (callback != nullptr) {
        ModelRenderStateUpdateArg arg{material, this};
        callback->onRenderStateUpdate(arg);
    }
}

}  // namespace gsys
