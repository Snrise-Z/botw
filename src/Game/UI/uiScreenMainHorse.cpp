#include "Game/UI/uiScreenMainHorse.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actFootRotationRideInfo.h"
#include "Game/Actor/actRideable.h"
#include "Game/UI/uiManager.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorse.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

/// Reads the named game-data flag. Undecompiled helper shared by the UI screens.
/// 0x7100900c48: returns whether the flag was copied.
bool getFlagInt(s32* value, const sead::SafeString& name);

namespace uking::ui {

static const sead::SafeString sLayoutName("MainHorse_00");
static const sead::SafeString sHorseCurrentChargeNum("Horse_CurrentChargeNum");
static const sead::SafeString sHorseCurrentExtraChargeNum("Horse_CurrentExtraChargeNum");

// NON_MATCHING: the pointer members are cleared with two memsets instead of the target's single
// memset followed by individual stores; the values written are identical.
ScreenMainHorse::ScreenMainHorse() {
    mNumAnimator = nullptr;
    for (s32 i = 0; i < NumSpeedUpEx; ++i) {
        mSpeedUpExGoAnimators[i] = nullptr;
        mSpeedUpExTypeAnimators[i] = nullptr;
    }
    mExtraInAnimator = nullptr;
    mExUseAnimator = nullptr;
}

ScreenMainHorse::~ScreenMainHorse() = default;

const char* ScreenMainHorse::getLayoutName_() const {
    return sLayoutName.cstr();
}

// NON_MATCHING: only the loop induction variable and register allocation differ; the calls and
// their string arguments are identical.
void ScreenMainHorse::initializeImpl(sead::Heap* heap) {
    for (s32 i = 0; i < NumSpeedUp; ++i) {
        sead::FixedSafeString<32> name;
        name.format("Pa_SpeedUp_%02d", i);
        eui::LayoutEx* parts = mLayout->findPartsLayout(name.cstr());
        if (!parts)
            continue;

        mSpeedUpLayouts[i] = parts;
        mSpeedUpGoAnimators[i] = parts->tryCreateAnimatorAuto("Go", false);
        mSpeedUpReAnimators[i] = parts->tryCreateAnimatorAuto("Re", false);
        mSpeedUpFlashAnimators[i] = parts->tryCreateAnimatorAuto("Flash", false);
        parts->startAnimCloseImpl_(false, true);
        mSpeedUpTypeAnimators[i] = parts->tryCreateAnimatorAuto("Type", false);
        if (mSpeedUpTypeAnimators[i])
            mSpeedUpTypeAnimators[i]->Stop(0.0f);
        mSpeedUpLoopDLCAnimators[i] = parts->tryCreateAnimatorAuto("LoopDLC", false);
    }

    mNumAnimator = mLayout->tryCreateAnimatorAuto("Num", false);
    mExtraInAnimator = mLayout->tryCreateAnimatorAuto("ExtraIn", false);
    mExUseAnimator = mLayout->tryCreateAnimatorAuto("ExUse", false);

    for (s32 i = 0; i < NumSpeedUpEx; ++i) {
        sead::FixedSafeString<32> name;
        name.format("Pa_SpeedUpEx_%02d", i);
        eui::LayoutEx* parts = mLayout->findPartsLayout(name.cstr());
        if (!parts)
            continue;

        mSpeedUpExLayouts[i] = parts;
        mSpeedUpExGoAnimators[i] = parts->tryCreateAnimatorAuto("Go", false);
        parts->startAnimCloseImpl_(false, true);
        mSpeedUpExTypeAnimators[i] = parts->tryCreateAnimatorAuto("Type", false);
        if (mSpeedUpExTypeAnimators[i])
            mSpeedUpExTypeAnimators[i]->Stop(1.0f);
    }

    initDurationTimerSeconds(&mTimer, 0.0001f);
    updateDurationTimerAndCheckEnded(&mTimer);
}

// NON_MATCHING: the extra-charge range check keeps an explicit negative test instead of folding
// it into the unsigned bound check, and the stop frame is rematerialised rather than reused; the
// computed values are identical.
void ScreenMainHorse::onUpdate() {
    auto* horse = uking::act::PlayerInfo::instance()->getRiddenHorse();
    if (!horse) {
        close(static_cast<eui::Screen::CloseOption>(-1));
        return;
    }

    s32 charge_num = 0;
    if (getFlagInt(&charge_num, sHorseCurrentChargeNum)) {
        if (mSpurCount < charge_num) {
            for (s32 i = mSpurCount; i < charge_num; ++i) {
                mSpeedUpFlashAnimators[i]->Stop(0.0f);
                mSpeedUpReAnimators[i]->PlayAuto(1.0f);
            }

            if (mIsInitialized && !isOverlayScreenOpenMaybe())
                invokeSoundLink2Event_("mc_RevivalSpur");
        } else if (charge_num < mSpurCount) {
            for (s32 i = charge_num; i < mSpurCount; ++i) {
                mSpeedUpFlashAnimators[i]->Stop(0.0f);
                mSpeedUpGoAnimators[i]->PlayAuto(1.0f);
            }
        }

        mSpurCount = charge_num;
    }

    if (mExtraInAnimator->mFrame != static_cast<f32>(mExtraInAnimator->GetFrameSize()))
        return;

    s32 extra_charge_num = 0;
    if (getFlagInt(&extra_charge_num, sHorseCurrentExtraChargeNum)) {
        if (extra_charge_num >= 0) {
            if (extra_charge_num < 3) {
                mSpeedUpExGoAnimators[extra_charge_num]->PlayAuto(1.0f);
                mExUseAnimator->PlayFromCurrent(eui::Animator::PlayType::Once, 1.0f);
            }
        }
        mExUseAnimator->PlayFromCurrent(eui::Animator::PlayType::Once, 1.0f);
    }

    if (mExUseAnimator->mRate == 0.0f)
        return;

    const s32 num = ksys::gdt::getFlag_Horse_CurrentExtraChargeNum();
    const f32 frame = mExUseAnimator->mFrame;
    const f32 frame_size = static_cast<f32>(mExUseAnimator->GetFrameSize());
    if (num > 3) {
        if (frame < 0.0f)
            return;
    } else if (frame < static_cast<f32>(3 - num) * (frame_size / 3.0f)) {
        return;
    }

    mExUseAnimator->Stop(num > 3 ? 0.0f :
                                   static_cast<f32>(3 - num) *
                                       (static_cast<f32>(mExUseAnimator->GetFrameSize()) / 3.0f));
}

// NON_MATCHING: the loop that resets the extra-charge spurs is unrolled instead of kept as a
// counted loop, the upgrade flag is read from a single byte rather than the whole word, and the
// register allocation differs; the operations and values are identical.
void ScreenMainHorse::onOpenStart() {
    auto* actor = uking::act::PlayerInfo::instance()->getRiddenHorse();
    if (!actor)
        return;

    auto* horse = static_cast<uking::act::HorseBase*>(actor);

    const auto* gparam = actor->getParam()->getRes().mGParamList;
    mSpurMax = gparam->getHorse()->mGearTopChargeNum.ref();

    if (auto* rideable = actor->getRideable())
        mSpurMax = rideable->getGearTopChargeNum();

    for (s32 i = 0; i < mSpurMax; ++i) {
        eui::Animator* type = mSpeedUpTypeAnimators[i];
        if (type->mFrame == 2.0f) {
            type->Stop(0.0f);
            eui::Animator* loop = mSpeedUpLoopDLCAnimators[i];
            loop->nn::ui2d::AnimTransform::SetEnabled(false);
            loop->mRate = 0;
        }
    }

    if (horse->mUpgradeFlags.isOnBit(9)) {
        for (s32 i = mSpurMax - 1; i >= mSpurMax - 2; --i) {
            mSpeedUpTypeAnimators[i]->Stop(2.0f);
            mSpeedUpLoopDLCAnimators[i]->nn::ui2d::AnimTransform::SetEnabled(true);
            mSpeedUpLoopDLCAnimators[i]->PlayRandom(eui::Animator::PlayType::Loop, 1.0f);
        }
    }

    mSpurMax = sead::Mathi::clamp(mSpurMax, 0, 10);
    mNumAnimator->Stop(static_cast<f32>(mSpurMax - 1));

    mSpurCount = ksys::gdt::getFlag_Horse_CurrentChargeNum();

    for (s32 i = 0; i < NumSpeedUp; ++i) {
        mSpeedUpGoAnimators[i]->StopAtMax();
        mSpeedUpTypeAnimators[i]->Stop(0.0f);
        mSpeedUpReAnimators[i]->StopAtMax();
    }

    const s32 extra_charge_num = ksys::gdt::getFlag_Horse_CurrentExtraChargeNum();
    if (extra_charge_num <= 0) {
        mExtraInAnimator->StopAtMin();
        mExUseAnimator->StopAtMin();
        return;
    }

    mExtraInAnimator->StopAtMax();
    mSpeedUpExGoAnimators[0]->StopAtMin();
    if (extra_charge_num == 1) {
        mSpeedUpExGoAnimators[1]->StopAtMax();
        mSpeedUpExGoAnimators[2]->StopAtMax();
    } else {
        mSpeedUpExGoAnimators[1]->StopAtMin();
        if (extra_charge_num <= 2)
            mSpeedUpExGoAnimators[2]->StopAtMax();
        else
            mSpeedUpExGoAnimators[2]->StopAtMin();
    }

    if (extra_charge_num > 3) {
        mExUseAnimator->Stop(0.0f);
    } else {
        mExUseAnimator->Stop(static_cast<f32>(3 - extra_charge_num) *
                             (static_cast<f32>(mExUseAnimator->GetFrameSize()) / 3.0f));
    }
}

void ScreenMainHorse::onCloseEnd() {
    eui::Animator* animator = mNumAnimator;
    animator->nn::ui2d::AnimTransform::SetEnabled(false);
    animator->mRate = 0;

    animator = mExtraInAnimator;
    animator->nn::ui2d::AnimTransform::SetEnabled(false);
    animator->mRate = 0;

    animator = mExUseAnimator;
    animator->nn::ui2d::AnimTransform::SetEnabled(false);
    animator->mRate = 0;

    for (s32 i = 0; i < NumSpeedUp; ++i) {
        animator = mSpeedUpGoAnimators[i];
        animator->nn::ui2d::AnimTransform::SetEnabled(false);
        animator->mRate = 0;

        animator = mSpeedUpFlashAnimators[i];
        animator->nn::ui2d::AnimTransform::SetEnabled(false);
        animator->mRate = 0;

        animator = mSpeedUpReAnimators[i];
        animator->nn::ui2d::AnimTransform::SetEnabled(false);
        animator->mRate = 0;
    }

    for (s32 i = 0; i < NumSpeedUpEx; ++i) {
        animator = mSpeedUpExGoAnimators[i];
        animator->nn::ui2d::AnimTransform::SetEnabled(false);
        animator->mRate = 0;
    }
}

// NON_MATCHING: the store that resets the spur count is scheduled after the timer pointer is
// computed instead of before it; the values written are identical.
void ScreenMainHorse::updateSpurGauge() {
    if (isClosed())
        return;

    if (ksys::gdt::getFlag_Horse_IsOnChargePenalty()) {
        for (s32 i = 0; i < mSpurMax; ++i)
            mSpeedUpFlashAnimators[i]->Stop(1.0f);

        mSpurCount = 0;
        initDurationTimerSeconds(&mTimer, 1.0f);
    } else if (mSpurMax == ksys::gdt::getFlag_Horse_CurrentChargeNum()) {
        if (isDurationTimerFinished(&mTimer))
            close(static_cast<eui::Screen::CloseOption>(-1));
    } else {
        initDurationTimerSeconds(&mTimer, 1.0f);
    }

    updateDurationTimer(&mTimer);
}

// NON_MATCHING: only the stack frame size, the encoding of the bounds and sign checks, and the
// register allocation differ; the control flow and values are identical.
void ScreenMainHorse::openIfRidingHorse() {
    if (mOpenState == 1 || mOpenState == 2)
        return;

    auto* horse = uking::act::PlayerInfo::instance()->getRiddenHorse();
    if (!horse)
        return;

    if (auto* rideable = horse->getRideableUnchecked()) {
        const s32 charge_num = rideable->mGearTopChargeNum;
        if (charge_num <= 3)
            return;
        if (rideable->getRunnableFramesAtGearTop() <= 0.0f)
            return;
    }

    if (auto* player = uking::act::PlayerInfo::instance()->getPlayer_()) {
        auto* ride_info = player->getRideInfo();
        if (ride_info && (ride_info->mRideState & 3) != 3)
            return;
    }

    open(static_cast<eui::Screen::OpenOption>(1));
}

}  // namespace uking::ui
