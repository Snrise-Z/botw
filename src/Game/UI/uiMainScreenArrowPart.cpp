#include "Game/UI/uiMainScreenArrowPart.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

namespace {

/// The "icon applied" flag on the capture pane (0xdb), which the Pane header does not expose.
u8& paneIconAppliedFlag(nn::ui2d::Pane* pane) {
    return reinterpret_cast<u8*>(pane)[0xdb];
}

}  // namespace

MainScreenArrowPart::MainScreenArrowPart(eui::LayoutEx* owner) : PartBase(owner) {}

MainScreenArrowPart::~MainScreenArrowPart() = default;

void MainScreenArrowPart::init() {
    mDisableAnimator = mLayout->createAnimatorAuto("Disable", false);
    if (mDisableAnimator)
        mDisableAnimator->StopAtMin();

    mZoomAnimator = mLayout->createAnimatorAuto("Zoom", false);
    if (mZoomAnimator)
        mZoomAnimator->StopAtMin();

    mInValidAnimator = mLayout->createAnimatorAuto("InValid", false);
    if (mInValidAnimator)
        mInValidAnimator->StopAtMin();

    mNumOffAnimator = mLayout->createAnimatorAuto("NumOff", false);
    if (mNumOffAnimator)
        mNumOffAnimator->StopAtMin();

    mGanonAnimator = mLayout->createAnimatorAuto("Ganon", false);
    if (mGanonAnimator)
        mGanonAnimator->StopAtMin();

    mCapturePane = findPaneByName(mLayout, "N_Capture_00");
}

void MainScreenArrowPart::update() {
    // The bow animations are only shown in the states where the bow is displayed (1, 3, 5, 7).
    if (mState == 7 ||
        (static_cast<u32>(mState - 1) <= 4u && (static_cast<u32>(mState - 1) & 1u) == 0))
        updateBowChargeAndArrowCountAnims();
}

// NON_MATCHING: codegen only: the invalid animator's current frame is loaded once and reused by
// both arms, instead of being loaded separately in each arm.
void MainScreenArrowPart::updateBowChargeAndArrowCountAnims() {
    bool bow_charge_active = false;
    bool no_arrows = false;

    act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();
    if (player) {
        bow_charge_active = player->isBowChargeActive();
        if (act::return1_0())
            bow_charge_active |= act::isRuneAiming(player);

        if (player->isBowChargeActive() && !getEquippedBowArrowName(nullptr))
            no_arrows = getEquippedArrowCount() < 1;
    }

    if (mDisableAnimator && mDisableAnimator->mFrame != 0.0f)
        mDisableAnimator->StopAtMin();

    if (mZoomAnimator) {
        if (!bow_charge_active) {
            if (mZoomAnimator->mFrame != 0.0f && mZoomAnimator->mRate == 0.0f)
                mZoomAnimator->PlayFromCurrent(static_cast<eui::Animator::PlayType>(0), -1.0f);
        } else {
            const f32 ratio = getBowChargeRatio();
            const f32 frame_size = static_cast<f32>(mZoomAnimator->GetFrameSize());
            mZoomAnimator->Stop(ratio * frame_size);
        }
    }

    if (mInValidAnimator) {
        if (no_arrows) {
            if (mInValidAnimator->mFrame != static_cast<f32>(mInValidAnimator->GetFrameSize()))
                mInValidAnimator->StopAtMax();
        } else if (mInValidAnimator->mFrame != 0.0f) {
            mInValidAnimator->StopAtMin();
        }
    }
}

void MainScreenArrowPart::onOpenStart() {
    if (!mGanonAnimator)
        return;

    if (ksys::gdt::getBoolByKey("IsPlayed_Demo146_0", false))
        mGanonAnimator->StopAtMax();
    else
        mGanonAnimator->StopAtMin();
}

void MainScreenArrowPart::setArrowCount(s32 count) {
    if (mNumOffAnimator &&
        mNumOffAnimator->mFrame != static_cast<f32>(mNumOffAnimator->GetFrameSize()))
        mNumOffAnimator->StopAtMax();

    sead::FixedSafeString<32> text;
    text.format("%d", count);
    setWidgetString(mLayout, "T_BowNum_00", text);

    if (mCapturePane)
        paneIconAppliedFlag(mCapturePane) = 1;
}

void MainScreenArrowPart::resetNumOffAnim() {
    if (!mNumOffAnimator || mNumOffAnimator->mFrame == 0.0f)
        return;

    mNumOffAnimator->StopAtMin();
}

}  // namespace uking::ui
