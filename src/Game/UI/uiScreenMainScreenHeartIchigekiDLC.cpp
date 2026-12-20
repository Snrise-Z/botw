#include "Game/UI/uiScreenMainScreenHeartIchigekiDLC.h"

#include <math/seadMathCalcCommon.h>

#include "Game/UI/uiHeartGaugeState.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("MainScreenHeartIchigekiDLC_00");

ScreenMainScreenHeartIchigekiDLC::ScreenMainScreenHeartIchigekiDLC() {
    mCenterHeartAnimator = nullptr;
    mHeartGauge = nullptr;
    mHeartGaugePane = nullptr;
    mPaneState = PaneState::Idle;
}

ScreenMainScreenHeartIchigekiDLC::~ScreenMainScreenHeartIchigekiDLC() = default;

const char* ScreenMainScreenHeartIchigekiDLC::getLayoutName_() const {
    return sLayoutName.cstr();
}

void ScreenMainScreenHeartIchigekiDLC::initializeImpl(sead::Heap* heap) {
    mCenterHeartAnimator = mLayout->createAnimatorAuto("CenterHeart", true);

    eui::LayoutEx* parts = findPartsLayout_("Pa_HeartGauge_00");
    if (!parts)
        return;

    mHeartGauge = new (heap) HeartGauge();
    if (mHeartGauge) {
        mHeartGauge->init(parts, false);
        mHeartGauge->setAnimEnabled(true);
        mHeartGauge->setRateMax(0.0f);
    }

    mHeartGaugePane = findPane_("Pa_HeartGauge_00");
    refreshHeartGauge();
}

void ScreenMainScreenHeartIchigekiDLC::refreshHeartGauge() {
    if (!mHeartGauge)
        return;

    mHeartGauge->setTargetValue(lifeToHeartCount(HeartGaugeState::instance()->mLife));
    mHeartGauge->setDisplayedValue(mHeartGauge->getTargetValue());

    const s32 max_hearts =
        sead::Mathi::min(calcHeartCountFromQuarterLife(HeartGaugeState::instance()->mMaxLife -
                                                       HeartGaugeState::instance()->mExtraLife),
                         30);
    mHeartGauge->setMaxHearts(max_hearts, false);
    if (!mCenterHeartAnimator)
        return;
    if (!mHeartGaugePane)
        return;

    mCenterHeartAnimator->Stop(static_cast<f32>(max_hearts));
    mPaneState = PaneState::MovePending;
}

void ScreenMainScreenHeartIchigekiDLC::onUpdate() {
    if (mPaneState == PaneState::MovePending) {
        mPaneState = PaneState::Move;
    } else if (mPaneState == PaneState::Move) {
        if (nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName("N_Pos_00", true)) {
            const nn::util::Float3 pane_pos{{{pane->GetPosition().x, pane->GetPosition().y, 0.0f}}};
            mHeartGaugePane->SetPosition(pane_pos);
        }
        mPaneState = PaneState::Idle;
    }

    if (HeartGaugeState::instance()->mFlags & HeartGaugeState::Flag_Refresh) {
        refreshHeartGauge();
        return;
    }

    if (mOpenState == 1 || mOpenState == 2) {
        mHeartGauge->setTargetValue(lifeToHeartCount(HeartGaugeState::instance()->mLife));
        if (HeartGaugeState::instance()->mFlags & HeartGaugeState::Flag_LifeDecreasedToWholeHeart)
            invokeSoundLink2Event_("mc_HeartDown");
        if (HeartGaugeState::instance()->mFlags & HeartGaugeState::Flag_LifeDecreased)
            mHeartGauge->playDamageAnim();
        // The original only guards the update with this null check.
        if (mHeartGauge)
            mHeartGauge->update(getAnimationStep_());
    }
}

void ScreenMainScreenHeartIchigekiDLC::playHeartAlert() {
    if (mHeartGauge)
        playHeartGaugePinchAnim(mHeartGauge);
}

void ScreenMainScreenHeartIchigekiDLC::onCloseStart() {
    mHeartGauge->setDisplayedValue(mHeartGauge->getTargetValue());
    mHeartGauge->update(getAnimationStep_());
}

}  // namespace uking::ui
