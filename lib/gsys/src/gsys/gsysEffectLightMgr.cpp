#include <gsys/gsysEffectLightMgr.h>

#include "KingSystem/Graphics/aglLightPrePass.h"
#include "gsys/gsysMaskedSpotLight.h"

namespace gsys {

EffectLightMgr::~EffectLightMgr() {}

// NON_MATCHING: identical logic; the compiler loads the light manager's setVisibleDirect target
// after its arguments, whereas the original loads it before them (instruction scheduling only).
void EffectLightMgr::setLight(s32* pointLightIndex, s32* spotLightIndex,
                              agl::lght::LightPrePass* lightPrePass,
                              MaskedSpotLight* maskedSpotLight) {
    maskedSpotLight->setEnable(false);

    for (s32 category = 0; category < 3; category++) {
        const s32 count = mNumPlacements[category];
        for (s32 placement = 0; placement < count; placement++) {
            const EffectLightData* data;
            if (mNumCategories > static_cast<u32>(category) &&
                mCapacity > static_cast<u32>(placement))
                data = &mData[category + static_cast<s32>(mNumCategories) * placement];
            else
                data = &mData[0];

            const f32 specularSize = data->mSpecularSize;
            const u32 flags = data->mFlags;

            if ((flags & EffectLightData::Flag_Spot) == 0) {
                const bool enable = specularSize >= 0.0f;
                const s32 index = *pointLightIndex;
                lightPrePass->setPointLight(index, data->mPosition, data->mRadius,
                                            data->mDiffuseColor, data->mDamp, enable,
                                            data->mSpecularColor, specularSize);
                lightPrePass->mPointLightMgr->setVisibleDirect(index, data->mVisibility);
                (*pointLightIndex)++;
            } else if ((flags & EffectLightData::Flag_Masked) == 0) {
                const bool enable = specularSize >= 0.0f;
                const s32 index = *spotLightIndex;
                lightPrePass->setSpotLight(index, data->mPosition, data->mDirection, data->mAngle,
                                           data->mRadius, data->mDiffuseColor, data->mDamp,
                                           data->mAngleDamp, enable, data->mSpecularColor);
                lightPrePass->mSpotLightMgr->setVisibleDirect(index, data->mVisibility);
                (*spotLightIndex)++;
            } else {
                const bool enable = specularSize >= 0.0f;
                maskedSpotLight->setEnable(true);
                maskedSpotLight->mPosition = data->mPosition;
                maskedSpotLight->mDirection = data->mDirection;
                maskedSpotLight->mAngle = data->mAngle;
                maskedSpotLight->mLength = data->mRadius;
                maskedSpotLight->mDiffuseColor = data->mDiffuseColor;
                maskedSpotLight->mDistDamp = data->mDamp;
                maskedSpotLight->mAngleDamp = data->mAngleDamp;
                maskedSpotLight->mIsEnableSpecular = enable;
                maskedSpotLight->mSpecularColor = data->mSpecularColor;
            }
        }
    }
}

}  // namespace gsys
