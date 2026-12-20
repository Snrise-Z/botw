#include <gsys/gsysEffectLensFlareMgr.h>

#include "KingSystem/Graphics/aglFxOccludedEffectMgr.h"
#include "effect/aglFxOfxLensFlare.h"

namespace gsys {

EffectLensFlareMgr::~EffectLensFlareMgr() {}

// NON_MATCHING: identical logic; in the compiler-unrolled last category the compiler represents
// the placement counter and the running instance index with a single merged counter (one-based),
// whereas the original keeps the two counters separate. All values and the control flow match.
void EffectLensFlareMgr::setLensFlare(agl::fx::OccludedEffectMgr& mgr) {
    s32 typeIndex = -1;
    for (s32 i = 0; i < mgr.mNumOfxTypes; i++) {
        if (mgr.mOfxType[i] == agl::fx::OfxLensFlareDynamic::sTypeInfo->id) {
            typeIndex = i;
            break;
        }
    }

    const s32 instanceNum = mgr.mNumOfx[typeIndex];
    for (s32 i = 0; i < instanceNum; i++)
        mgr.getOfx<agl::fx::OfxLensFlareDynamic>(i)->setEnable(false);

    s32 index = 0;
    for (s32 category = 0; category < 3; category++) {
        const s32 count = mNumPlacements[category];
        if (count < 1)
            continue;

        for (s32 placement = 0; placement < count; placement++) {
            const EffectLensFlareData* data;
            if (mNumCategories > static_cast<u32>(category) &&
                mCapacity > static_cast<u32>(placement))
                data = &mData[category + mNumCategories * placement];
            else
                data = &mData[0];

            agl::fx::OfxLensFlareDynamic* ofx = mgr.getOfx<agl::fx::OfxLensFlareDynamic>(index);
            ofx->setEnable(true);
            ofx->setParam(data->mPresetIndex, data->mIntensity, data->mPosition, data->mSize,
                          data->mColor, false);

            index++;
            if (index >= instanceNum)
                return;
        }
    }
}

}  // namespace gsys
