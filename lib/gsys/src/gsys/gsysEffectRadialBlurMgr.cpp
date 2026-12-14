#include <gsys/gsysEffectRadialBlurMgr.h>

#include <cstring>

#include "KingSystem/Graphics/aglFxRadialBlur.h"
#include "gsys/gsysParticleScene.h"

namespace gsys {

namespace {

void copyBlurParameter(agl::fx::RadialBlur::BlurParameter& dst,
                       const agl::fx::RadialBlur::BlurParameter& src) {
    dst.mType = src.mType;
    dst.mGroup = src.mGroup;
    dst.mPriority = src.mPriority;
    std::memcpy(dst.mParams, src.mParams, sizeof(dst.mParams));
}

}  // namespace

EffectRadialBlurMgr::~EffectRadialBlurMgr() {}

// NON_MATCHING: identical logic; the compiler allocates registers and schedules the blur
// parameter copies differently (the original keeps more counters live and spills fewer values).
void EffectRadialBlurMgr::setRadialBlur(ParticleScene* scene, agl::fx::RadialBlur& radialBlur) {
    radialBlur.mFlags = 0;
    radialBlur.mUsedNum = radialBlur.mNum < 0 ? radialBlur.mNum : 0;

    const s32 viewNum = scene->getViewNum();
    s32 written = 0;

    for (s32 category = 0; category < 3; category++) {
        const s32 count = mNumPlacements[category];
        if (count < 1)
            continue;

        if (viewNum >= 1) {
            for (s32 placement = 0; placement < count; placement++) {
                const EffectRadialBlurData* data;
                if (mNumCategories > static_cast<u32>(category) &&
                    mCapacity > static_cast<u32>(placement))
                    data = &mData[category + static_cast<s32>(mNumCategories) * placement];
                else
                    data = &mData[0];

                if (data->mEnabled) {
                    copyBlurParameter(radialBlur.mInlineElement, data->mBlurParameter);
                    for (s32 view = 0; view < viewNum; view++) {
                        const u32 mask = 1u << view;
                        if (data->mVisibility & mask)
                            radialBlur.mFlags |= mask;
                        else
                            radialBlur.mFlags &= ~mask;
                    }
                } else {
                    if (written >= radialBlur.mNum)
                        break;

                    // Fall back to the first entry if the destination storage is exhausted.
                    const s32 index = written < radialBlur.mNum ? written : 0;
                    copyBlurParameter(radialBlur.mElements[index], data->mBlurParameter);

                    const s32 visibleIndex = written < radialBlur.mVisibilityNum ? written : 0;
                    u32* visibility = &radialBlur.mVisibility[visibleIndex];
                    for (s32 view = 0; view < viewNum; view++) {
                        const u32 mask = 1u << view;
                        if (data->mVisibility & mask)
                            *visibility |= mask;
                        else
                            *visibility &= ~mask;
                    }
                    written++;
                    radialBlur.mUsedNum = written < radialBlur.mNum ? written : radialBlur.mNum;
                }
            }
        } else {
            for (s32 placement = 0; placement < count; placement++) {
                const EffectRadialBlurData* data;
                if (mNumCategories > static_cast<u32>(category) &&
                    mCapacity > static_cast<u32>(placement))
                    data = &mData[category + static_cast<s32>(mNumCategories) * placement];
                else
                    data = &mData[0];

                if (data->mEnabled) {
                    copyBlurParameter(radialBlur.mInlineElement, data->mBlurParameter);
                } else {
                    if (written >= radialBlur.mNum)
                        break;

                    const s32 index = written < radialBlur.mNum ? written : 0;
                    copyBlurParameter(radialBlur.mElements[index], data->mBlurParameter);
                    written++;
                    radialBlur.mUsedNum = written < radialBlur.mNum ? written : radialBlur.mNum;
                }
            }
        }
    }
}

}  // namespace gsys
