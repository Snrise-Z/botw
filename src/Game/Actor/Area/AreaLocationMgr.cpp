#include "Game/Actor/Area/AreaLocationMgr.h"

#include <new>

#include "Game/Scene/gameStageInfo.h"
#include "Game/UI/uiManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking {

namespace {
/// The name of the special location that is reported through mIsInMaronSpring.
const sead::SafeString cMaronSpring("MaronSpring");
}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(AreaLocationMgr)

void initAreaEntryArray(AreaEntry* entries) {
    for (s32 i = 0; i < 16; ++i) {
        entries[i].mType = -1;
        new (&entries[i].mLink) ksys::act::BaseProcLink();
    }
}

void finalizeAreaEntryArray(AreaEntry* entries) {
    for (s32 i = 15; i >= 0; --i)
        entries[i].mLink.reset();
}

// NON_MATCHING: clang fully unrolls the loop that initializes the ten location entries and
// schedules the member setup slightly differently; the logic is identical.
AreaLocationMgr::AreaLocationMgr() : mTransceiver(*this) {}

AreaLocationMgr::~AreaLocationMgr() {}

void AreaLocationMgr::init(sead::Heap*) {
    initCurrentLocation();
}

// NON_MATCHING: the clearing stores are scheduled differently; the logic is identical.
void AreaLocationMgr::initCurrentLocation() {
    mActiveLocations.clear();
    mFreeLocations.clear();
    mLocationsChanged = false;
    mAreasChanged = false;
    mUsingStageInfo = false;
    mIsInMaronSpring = false;

    for (AreaLocationInfo& info : mLocationEntries) {
        info.mName.clear();
        info.mPriority = -1;
        info.mType = -1;
        info.mLink.reset();
        mFreeLocations.pushBack(&info);
    }

    mCurrentLocationName.clear();
    mCurrentLocationPriority = -1;
    mCurrentLocationType = -1;
    mCurrentLocationLink.reset();
    mLocationTypeFlags = 0;
    mAreaTypeFlags = 0;

    mActiveAreas.clear();
    mFreeAreas.clear();
    for (AreaEntry& entry : mAreaEntries) {
        entry.mType = -1;
        entry.mLink.reset();
        mFreeAreas.pushBack(&entry);
    }

    if (uking::StageInfo::isCDungeon() || uking::StageInfo::isMainFieldDungeon()) {
        mUsingStageInfo = true;
        const sead::SafeString& name = uking::StageInfo::getCurrentMapName();
        mCurrentLocationName.copy(name);
        ksys::gdt::setFlag_SaveLocationName(name, false);
    } else {
        const char* name = nullptr;
        ksys::gdt::getFlag_SaveLocationName(&name);
        if (name)
            mCurrentLocationName.copy(name);
        mLocationsChanged = true;
    }
}

// NON_MATCHING: the two location flag loops and the inlined area receiver handling are scheduled
// slightly differently; the logic is identical.
int AreaLocationMgr::handleMessage(const ksys::Message& message) {
    if (!mUsingStageInfo && mLocationReceiver.receive(message)) {
        s32 flags = 0;
        if (mLocationReceiver.mIsEnter) {
            addLocation(mLocationReceiver.mInfo);
            for (AreaLocationInfo& info : mActiveLocations) {
                if (info.mType >= 0)
                    flags |= 1 << info.mType;
            }
        } else {
            removeLocation(mLocationReceiver.mInfo);
            for (AreaLocationInfo& info : mActiveLocations) {
                if (info.mType >= 0)
                    flags |= 1 << info.mType;
            }
        }
        mLocationTypeFlags = flags;
        return true;
    }
    if (!mAreaInOutReceiver.receive(message))
        return false;

    if (!mAreaInOutReceiver.mIsEnter) {
        removeArea(mAreaInOutReceiver.mData);
    } else if (mAreaInOutReceiver.mData.messageSet != -1) {
        AreaEntry* entry = mFreeAreas.popBack();
        if (entry) {
            entry->mType = mAreaInOutReceiver.mData.messageSet;
            entry->mLink = mAreaInOutReceiver.mData.link;
            mActiveAreas.pushBack(entry);
            mAreasChanged = true;
        }
    }
    return true;
}

// NON_MATCHING: the mActiveAreas size is reloaded in a different place and the area flag loop is
// scheduled differently; the logic is identical.
void AreaLocationMgr::postCalc() {
    uking::ui::Manager* ui_manager = uking::ui::Manager::instance();
    if (ui_manager->mMenuType - 1 < 4)
        return;
    if (ui_manager->mStateFlags & 0x18)
        return;
    if (ui_manager->mMenuState == 1)
        return;

    if (!mUsingStageInfo) {
        if (removeDeadLocations())
            mLocationsChanged = true;
        if (mLocationsChanged)
            updateCurrentLocationName();
    }

    if (removeDeadAreas())
        mAreasChanged = true;

    if (!mAreasChanged)
        return;

    s32 flags = 0;
    for (AreaEntry& entry : mActiveAreas) {
        const u32 type = static_cast<u32>(entry.mType);
        if (type < 9)
            flags |= 1 << type;
    }
    mAreaTypeFlags = flags;
    mAreasChanged = false;
}

// NON_MATCHING: repeated bounds-checked loads of the active location array are coalesced
// differently, so the function is slightly shorter; the logic is identical.
bool AreaLocationMgr::removeDeadLocations() {
    bool removed = false;
    for (s32 i = 0; i < mActiveLocations.size(); ++i) {
        AreaLocationInfo* info = mActiveLocations[i];
        if (info->mLink.hasProc())
            continue;

        info->mName.clear();
        info->mPriority = -1;
        info->mType = -1;
        info->mLink.reset();
        mFreeLocations.pushBack(mActiveLocations[i]);
        mActiveLocations.erase(i, 1);
        removed = true;
        --i;
    }
    return removed;
}

// NON_MATCHING: repeated bounds-checked loads of the active area array are coalesced differently,
// so the function is slightly shorter; the logic is identical.
bool AreaLocationMgr::removeDeadAreas() {
    bool removed = false;
    for (s32 i = 0; i < mActiveAreas.size(); ++i) {
        AreaEntry* entry = mActiveAreas[i];
        if (entry->mLink.hasProc())
            continue;

        entry->mType = -1;
        entry->mLink.reset();
        mFreeAreas.pushBack(entry);
        mActiveAreas.erase(i, 1);
        removed = true;
        --i;
    }
    return removed;
}

// NON_MATCHING: the selection loop is scheduled differently; the logic is identical.
void AreaLocationMgr::updateCurrentLocationName() {
    AreaLocationInfo* selected = nullptr;
    bool is_maron_spring = false;
    s32 flags = 0;

    const s32 count = mActiveLocations.size();
    if (count >= 1) {
        selected = mActiveLocations[0];
        flags = selected->mType >= 0 ? 1 << selected->mType : 0;
        is_maron_spring = selected->mName == cMaronSpring;

        for (s32 i = 1; i < count; ++i) {
            AreaLocationInfo* info = mActiveLocations[i];
            if (!is_maron_spring)
                is_maron_spring = info->mName == cMaronSpring;
            if (selected->mPriority < info->mPriority)
                selected = info;
            if (info->mType >= 0)
                flags |= 1 << info->mType;
        }
    }

    if (selected) {
        if (mCurrentLocationName != selected->mName)
            ksys::gdt::setFlag_SaveLocationName(selected->mName, false);
        mCurrentLocationName.copy(selected->mName);
        mCurrentLocationPriority = selected->mPriority;
        mCurrentLocationType = selected->mType;
        mCurrentLocationLink = selected->mLink;
    } else {
        if (!mCurrentLocationName.isEmpty())
            ksys::gdt::setFlag_SaveLocationName(sead::SafeString(), false);
        mCurrentLocationName.clear();
        mCurrentLocationPriority = -1;
        mCurrentLocationType = -1;
        mCurrentLocationLink.reset();
    }

    mLocationTypeFlags = flags;
    mIsInMaronSpring = is_maron_spring;
    mLocationsChanged = false;
}

// NON_MATCHING: the destination and source addresses for the current location link are computed
// in the opposite order; the logic is identical.
void AreaLocationMgr::addLocation(const AreaLocationInfo& info) {
    if (info.mName.isEmpty())
        return;

    const s32 count = mActiveLocations.size();
    for (s32 i = 0; i < count; ++i) {
        if (mActiveLocations[i]->mLink == info.mLink)
            return;
    }

    AreaLocationInfo* entry = mFreeLocations.popBack();
    if (!entry)
        return;

    entry->mName.copy(info.mName);
    entry->mPriority = info.mPriority;
    entry->mType = info.mType;
    entry->mLink = info.mLink;
    // Divine Beast interiors are reported as dungeons.
    if (entry->mType == 43)
        entry->mType = 17;
    mActiveLocations.pushBack(entry);
    mLocationsChanged = true;
}

void AreaLocationMgr::removeLocation(const AreaLocationInfo& info) {
    const s32 count = mActiveLocations.size();
    for (s32 i = 0; i < count; ++i) {
        if (mActiveLocations[i]->mLink != info.mLink)
            continue;

        AreaLocationInfo* entry = mActiveLocations[i];
        entry->mName.clear();
        entry->mPriority = -1;
        entry->mType = -1;
        entry->mLink.reset();
        mFreeLocations.pushBack(mActiveLocations[i]);
        mActiveLocations.erase(i, 1);
        mLocationsChanged = true;
        break;
    }
}

// NON_MATCHING: the bounds check of the active area lookup is repeated after the link comparison
// instead of being reused, and the surrounding stores are scheduled slightly differently; the
// logic is identical.
void AreaLocationMgr::removeArea(const action::MessageSenderPlayerAreaInOut::MessageData& data) {
    const s32 count = mActiveAreas.size();
    for (s32 i = 0; i < count; ++i) {
        if (mActiveAreas[i]->mType != data.messageSet)
            continue;
        if (mActiveAreas[i]->mLink != data.link)
            continue;

        mActiveAreas[i]->mType = -1;
        mActiveAreas[i]->mLink.reset();
        mFreeAreas.pushBack(mActiveAreas[i]);
        mActiveAreas.erase(i, 1);
        mAreasChanged = true;
        break;
    }
}

bool AreaLocationMgr::isInField() const {
    return mLocationTypeFlags & 1;
}

bool AreaLocationMgr::isInDungeon() const {
    return mLocationTypeFlags & ((1 << 2) | (1 << 17));
}

bool AreaLocationMgr::isInBattleArea() const {
    return mAreaTypeFlags & 1;
}

bool AreaLocationMgr::isInClimbableArea() const {
    return mAreaTypeFlags & (1 << 1);
}

bool AreaLocationMgr::isInLimitedSpeedArea() const {
    return mAreaTypeFlags & (1 << 2);
}

bool AreaLocationMgr::isInWaterArea() const {
    return mAreaTypeFlags & (1 << 3);
}

bool AreaLocationMgr::isInCookPotArea() const {
    return mAreaTypeFlags & (1 << 4);
}

bool AreaLocationMgr::isInParagliderArea() const {
    return mAreaTypeFlags & (1 << 5);
}

bool AreaLocationMgr::isInASKeyOverrideArea() const {
    return mAreaTypeFlags & (1 << 6);
}

bool AreaLocationMgr::isAmiiboProhibited() const {
    if (mAreaTypeFlags & (1 << 7))
        return true;
    return mLocationTypeFlags & 1;
}

bool AreaLocationMgr::isInItemCommandArea() const {
    return mAreaTypeFlags & (1 << 8);
}

}  // namespace uking
