#include "Game/UI/uiScreenDLCSinJuAkashiNum.h"

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/System/UI/euiAnimator.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("DLCSinJuAkashiNum_00");

extern ksys::frm::State<ScreenDLCSinJuAkashiNum> sStateDLCSinJuAkashiNumInit;
extern ksys::frm::State<ScreenDLCSinJuAkashiNum> sStateDLCSinJuAkashiNumWait;
extern ksys::frm::State<ScreenDLCSinJuAkashiNum> sStateDLCSinJuAkashiNumNumCount;

// NON_MATCHING: The original accesses the layout name within a group of static objects;
// here the compiler addresses the same SafeString directly.
const char* ScreenDLCSinJuAkashiNum::getLayoutName_() const {
    return sLayoutName.cstr();
}

s32 ScreenDLCSinJuAkashiNum::getHeroSealCountForCurrentChampion() const {
    switch (mRelicPattern) {
    case 0:
        return PauseMenuDataMgr::instance()->getItemCount("Obj_DLC_HeroSeal_Goron");
    case 1:
        return PauseMenuDataMgr::instance()->getItemCount("Obj_DLC_HeroSeal_Zora");
    case 2:
        return PauseMenuDataMgr::instance()->getItemCount("Obj_DLC_HeroSeal_Rito");
    case 3:
        return PauseMenuDataMgr::instance()->getItemCount("Obj_DLC_HeroSeal_Gerudo");
    default:
        return 0;
    }
}

void ScreenDLCSinJuAkashiNum::onOpenEnd() {
    if (mMode == Mode_Timed) {
        mTargetCount = getHeroSealCountForCurrentChampion();
        mMessageTransceiver.changeState(&sStateDLCSinJuAkashiNumNumCount);
    } else if (mMode == Mode_GetDemo) {
        mMessageTransceiver.changeState(&sStateDLCSinJuAkashiNumNumCount);
    } else {
        mMessageTransceiver.changeState(&sStateDLCSinJuAkashiNumWait);
    }
}

void ScreenDLCSinJuAkashiNum::onCloseStart() {
    mMessageTransceiver.changeState(&sStateDLCSinJuAkashiNumInit);
}

void ScreenDLCSinJuAkashiNum::waitRun() {
    mTargetCount = getHeroSealCountForCurrentChampion();
    if (mMode == Mode_Normal && !mOpenRequested)
        return;
    if (mCurrentCount != mTargetCount)
        mMessageTransceiver.changeState(&sStateDLCSinJuAkashiNumNumCount);
}

void ScreenDLCSinJuAkashiNum::waitLeave() {
    mOpenRequested = false;
}

// NON_MATCHING: Clang uses a conditional negation for the magnitude instead of a sign mask.
// The unsigned subtraction keeps the original wraparound even for the minimum signed value.
void ScreenDLCSinJuAkashiNum::numCountEnter() {
    const s32 diff = s32(u32(mTargetCount) - u32(mCurrentCount));
    if (diff != 0) {
        const s32 magnitude = diff < 0 ? s32(0u - u32(diff)) : diff;
        if (magnitude >= 2)
            mGhostPart.setCountDiff(diff);
        else if (auto* flash = mGhostPart.getFlashAnimator())
            flash->PlayAuto(1.0f);

        if (diff > 0)
            invokeSoundLink2Event_("mc_CountUpAkashi");
        else
            invokeSoundLink2Event_("mc_CountDownAkashi");
    }
    mLastItemCount = getHeroSealCountForCurrentChampion();
}

void ScreenDLCSinJuAkashiNum::appearCountEnter() {
    initDurationTimerSeconds(&mTimer, 5.0f);
    mLastItemCount = getHeroSealCountForCurrentChampion();
}

void ScreenDLCSinJuAkashiNum::appearCountRun() {
    const s32 count = getHeroSealCountForCurrentChampion();
    if (mLastItemCount != count) {
        mTargetCount = count;
        mLastItemCount = count;
        mMessageTransceiver.changeState(&sStateDLCSinJuAkashiNumNumCount);
        return;
    }

    mLastItemCount = count;
    if (updateDurationTimerAndCheckEnded(&mTimer)) {
        mOpenRequested = false;
        close(static_cast<CloseOption>(-1));
    }
}

}  // namespace uking::ui
