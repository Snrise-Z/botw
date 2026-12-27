#include "Game/UI/uiMapMarkerChallenge.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Quest/qstIndicator.h"

namespace uking::ui {

// NON_MATCHING: the inlined base destructor copies the default positions via the GOT
// component by component and pairs the reset stores differently.
MapMarkerChallenge::~MapMarkerChallenge() {
    mInfo = nullptr;
    mFlagHandle = ksys::gdt::InvalidHandle;
}

void MapMarkerChallenge::resolveFlagHandle() {
    if (mInfo && mInfo->off_flag && mInfo->off_flag[0] != '\0')
        mFlagHandle = ksys::gdt::Manager::instance()->getBoolHandle(mInfo->off_flag);
}

void MapMarkerChallenge::updateVisibility() {
    if (mFlagHandle != ksys::gdt::InvalidHandle)
        setVisible(!ksys::gdt::getFlagGenericBool(mFlagHandle));
    else if (mInfo)
        setVisible(true);
}

void MapMarkerChallenge::updateVisibilityOnFlagChange() {
    if (!ksys::gdt::Manager::instance()->getParam().get().getBuffer()->hasCopiedBoolFlags() ||
        mFlagHandle == ksys::gdt::InvalidHandle)
        return;

    const bool visible = !ksys::gdt::getFlagGenericBool(mFlagHandle);
    if (visible != ((mFlags >> 4) & 1))
        setVisible(visible);
}

void MapMarkerChallenge::applyFlag200State() {
    setFlag200AndQueueChange(true);
}

}  // namespace uking::ui
