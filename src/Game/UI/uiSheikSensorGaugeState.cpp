#include "Game/UI/uiSheikSensorGaugeState.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/XLink/XLink.h"

namespace uking::ui {

SEAD_SINGLETON_DISPOSER_IMPL(SheikSensorGaugeState)

// clang otherwise drops the vtable-pointer store from this no-op destructor; the empty asm
// barrier keeps it so the emitted code matches the original.
SheikSensorGaugeState::~SheikSensorGaugeState() {
    asm volatile("" ::: "memory");
}

bool SheikSensorGaugeState::isTargetSet() const {
    return mIsTargetSet;
}

void SheikSensorGaugeState::initTimers() {
    initDurationTimerSeconds(&mTimerA, mTimerASeconds);
    initDurationTimerSeconds(&mTimerB, mTimerBSeconds);
    XLink::setGlobalPropertyValue(XLink::sInstance, 0x1a, 10000.0f);
    XLink::setGlobalPropertyValue(XLink::sInstance, 0x1b, 0.0f);
}

void SheikSensorGaugeState::syncTarget(bool force) {
    if (!force)
        return;

    mTargetState.mTarget = MapAppDataMgr::instance()->getSheikSensorSearchMode();
    getSheikSensorSlot0ActorName(&mName);
}

void SheikSensorGaugeState::checkTargetChanged() {
    markDirtyIfTargetChanged();
}

void SheikSensorGaugeState::markDirtyIfTargetChanged() {
    const s32 mode = MapAppDataMgr::instance()->getSheikSensorSearchMode();
    if (mode == mTargetState.mTarget) {
        if (mode != 1)
            return;

        sead::FixedSafeString<64> name;
        getSheikSensorSlot0ActorName(&name);
        if (name.isEqual(mName))
            return;
    }

    mResetRequested = true;
}

void SheikSensorGaugeState::clearTarget() {
    mIsTargetSet = false;
    mRatio = 1.0f;
}

void SheikSensorGaugeState::getSheikSensorSlot0ActorName(sead::FixedSafeString<64>* out) const {
    const char* actor_name;
    sead::FixedSafeString<64> name;
    ksys::gdt::getFlag_ActorName_SeakSensor_Slot0(&actor_name);
    name.copy(actor_name);
    out->copy(name);
}

}  // namespace uking::ui
