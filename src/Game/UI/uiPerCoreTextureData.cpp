#include "Game/UI/uiPerCoreTextureData.h"

#include <basis/seadNew.h>
#include <common/aglTextureData.h>
#include <mc/seadCoreInfo.h>
#include "Game/UI/uiUtils.h"

namespace uking::ui {

PerCoreTextureData::PerCoreTextureData() {
    for (s32 i = 0; i < 3; ++i)
        mTextures[i] = new (getHeap(), 0x2000) agl::TextureData();
}

PerCoreTextureData::~PerCoreTextureData() {
    for (s32 i = 0; i < 3; ++i) {
        delete mTextures[i];
        mTextures[i] = nullptr;
    }
}

// NON_MATCHING: the compiler folds the "core >= 3" clamp into a "core > 2" comparison and
// swaps the operands of the select; equivalent expression form only.
agl::TextureData* PerCoreTextureData::getForCurrentCore() {
    s32 core = sead::CoreInfo::getCurrentCoreId();
    if (u32(core) >= 3)
        core = 0;

    return mTextures[core];
}

}  // namespace uking::ui
