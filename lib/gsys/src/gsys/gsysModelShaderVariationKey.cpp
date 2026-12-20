#include <gsys/gsysModelShaderVariationKey.h>

#include <driver/aglGraphicsDriverMgr.h>
#include <nn/g3d/g3d_ResShaderOption.h>
#include <nn/g3d/g3d_ResShaderProgram.h>
#include <nn/g3d/g3d_ResShadingModel.h>
#include <nn/g3d/g3d_ShaderSelector.h>
#include <nn/g3d/g3d_ShadingModelObj.h>
#include <nn/util/util_ResDic.h>

#include "gsys/gsysModelShaderArchive.h"

namespace gsys {

ModelShaderVariationKey::ModelShaderVariationKey() : mCount(0) {}

void ModelShaderVariationKey::pushBack(const char* name, const char* value) {
    mNames[mCount] = name;
    mValues[mCount] = value;
    mCount = mCount + 1;
}

// NON_MATCHING: the shading model pointer of the selector is hoisted out of the loop and the loop
// bound is spilled to the stack, while the original reloads the shading model on every iteration
// and keeps the loop bound in a register (reloading it after WriteDynamicKey); the emitted
// instructions and the control flow are otherwise the same.
const nn::g3d::ResShaderProgram*
ModelShaderVariationKey::search(nn::g3d::ShaderSelector* selector) const {
    selector->ClearDynamicKey();

    for (s32 i = 0; i < mCount; ++i) {
        const nn::g3d::ResShadingModel* shading_model =
            selector->mShadingModelObj->getResShadingModel();

        // A dynamic option is selected by the material: its name selects the option and the
        // value selects one of the choices of that option.
        if (const nn::util::ResDic* option_dic = shading_model->mDynamicOptionDic) {
            const s32 option_index = option_dic->FindIndex(mNames[i]);
            if (option_index != nn::util::ResDic::Npos) {
                const nn::util::ResDic* choices =
                    shading_model->mShaderOptions[option_index].mChoiceDic;
                if (choices == nullptr)
                    continue;

                const s32 choice_index = choices->FindIndex(mValues[i]);
                if (choice_index == nn::util::ResDic::Npos)
                    continue;

                selector->WriteDynamicKey(option_index, choice_index);
                continue;
            }
        }

        // Static options are part of the static key, which the selector builds itself, so the
        // dictionary is only probed: a matching name is not written to the dynamic key.
        if (const nn::util::ResDic* option_dic = shading_model->mStaticOptionDic)
            static_cast<void>(option_dic->FindIndex(mNames[i]));
    }

    auto* cache = static_cast<ModelShaderArchive::ShaderProgramCache*>(
        selector->mShadingModelObj->getResShadingModel()->mEx);
    if (cache != nullptr) {
        cache->mCS.lock();
        selector->UpdateVariation(agl::driver::GraphicsDriverMgr::instance()->getDevice());
        cache->mCS.unlock();
    } else {
        selector->UpdateVariation(agl::driver::GraphicsDriverMgr::instance()->getDevice());
    }

    return selector->mResult;
}

}  // namespace gsys
