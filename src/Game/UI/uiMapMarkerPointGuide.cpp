#include "Game/UI/uiMapMarkerPointGuide.h"

#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ui {

// NON_MATCHING: semantically the same, but the original tail-merges the flag handle computation
// and store that follow the bool/s32 branches and lays the flag-type branches out in the opposite
// order; our compiler duplicates that store per branch and schedules the manager loads differently.
void MapMarkerPointGuide::resolveFlagHandles() {
    if (mIndex < 0)
        return;

    const char* key = nullptr;
    ksys::gdt::getFlag_MapApp_PointGuideVisibleKey(&key, mIndex, false);
    if (key != nullptr && key[0] != '\0') {
        auto* gdm = ksys::gdt::Manager::instance();
        const ksys::gdt::FlagType type = gdm->getParam().get1().getBuffer()->getFlagType(key);
        mVisibleFlagType = type;
        if (type == ksys::gdt::FlagType::S32)
            mVisibleFlag = gdm->getS32Handle(key);
        else if (type == ksys::gdt::FlagType::Bool)
            mVisibleFlag = gdm->getBoolHandle(key);
        else
            mVisibleFlag = ksys::gdt::InvalidHandle;
    }

    key = nullptr;
    ksys::gdt::getFlag_MapApp_PointGuideInvisibleKey(&key, mIndex, false);
    if (key != nullptr && key[0] != '\0') {
        auto* gdm = ksys::gdt::Manager::instance();
        const ksys::gdt::FlagType type = gdm->getParam().get1().getBuffer()->getFlagType(key);
        mInvisibleFlagType = type;
        if (type == ksys::gdt::FlagType::S32)
            mInvisibleFlag = gdm->getS32Handle(key);
        else if (type == ksys::gdt::FlagType::Bool)
            mInvisibleFlag = gdm->getBoolHandle(key);
        else
            mInvisibleFlag = ksys::gdt::InvalidHandle;
    }
}

void MapMarkerPointGuide::updateVisibility() {
    bool visible = false;

    if (mVisibleFlag != ksys::gdt::InvalidHandle && mIndex != -1) {
        if (mVisibleFlagType == ksys::gdt::FlagType::Bool)
            visible = ksys::gdt::getFlagGenericBool(mVisibleFlag, false);
        else if (mVisibleFlagType == ksys::gdt::FlagType::S32)
            visible = ksys::gdt::getFlagGenericS32(mVisibleFlag, false) > 0;
    }

    if (mInvisibleFlag != ksys::gdt::InvalidHandle && mIndex != -1) {
        if (mInvisibleFlagType == ksys::gdt::FlagType::Bool)
            visible = visible & !ksys::gdt::getFlagGenericBool(mInvisibleFlag, false);
        else if (mInvisibleFlagType == ksys::gdt::FlagType::S32)
            visible = visible & (ksys::gdt::getFlagGenericS32(mInvisibleFlag, false) < 1);
    }

    setVisible(visible);
}

void MapMarkerPointGuide::updateVisibilityOnFlagChange() {
    if (!ksys::gdt::Manager::instance()->getParam().get().getBuffer()->hasCopiedFlags())
        return;

    bool visible = false;

    if (mVisibleFlag != ksys::gdt::InvalidHandle && mIndex != -1) {
        if (mVisibleFlagType == ksys::gdt::FlagType::Bool)
            visible = ksys::gdt::getFlagGenericBool(mVisibleFlag, false);
        else if (mVisibleFlagType == ksys::gdt::FlagType::S32)
            visible = ksys::gdt::getFlagGenericS32(mVisibleFlag, false) > 0;
    }

    if (mInvisibleFlag != ksys::gdt::InvalidHandle && mIndex != -1) {
        if (mInvisibleFlagType == ksys::gdt::FlagType::Bool)
            visible = visible & !ksys::gdt::getFlagGenericBool(mInvisibleFlag, false);
        else if (mInvisibleFlagType == ksys::gdt::FlagType::S32)
            visible = visible & (ksys::gdt::getFlagGenericS32(mInvisibleFlag, false) < 1);
    }

    setVisible(visible);
}

}  // namespace uking::ui
