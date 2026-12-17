#include "Game/UI/uiMotorcycleGaugePart.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"
#include "Game/Actor/System/actMotorcycleMgr.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

MotorcycleGaugePart::Names MotorcycleGaugePart::sNames = {
    {},
    sead::Buffer<sead::SafeString>(9, &sNames.mAnimNameIn),
    sead::SafeString("In"),
    sead::SafeString("Meter"),
    sead::SafeString("GasOff"),
    sead::SafeString("Loop"),
    sead::SafeString("RecoverStartHolding"),
    sead::SafeString("RecoverEndHolding"),
    sead::SafeString("RecoverStartCursor"),
    sead::SafeString("RecoverEndCursor"),
    sead::SafeString("DemoOut"),
};

// clang otherwise drops the vtable-pointer store from this no-op destructor; the empty asm barrier
// keeps it so the emitted code matches the original.
MotorcycleGaugePart::~MotorcycleGaugePart() {
    asm volatile("" ::: "memory");
}

void MotorcycleGaugePart::init(eui::LayoutEx* layout) {
    mLayout = layout;
    createAnimators();
}

void MotorcycleGaugePart::createAnimators() {
    if (!mLayout)
        return;

    for (s32 i = 0; i < mAnimators.size(); ++i)
        mAnimators[i] = mLayout->createAnimatorAuto(sNames.mAnimNames[i].cstr(), true);

    if (mAnimators[0])
        mAnimators[0]->StopAtMax();
    if (mAnimators[1])
        mAnimators[1]->StopAtMax();
    if (mAnimators[2])
        mAnimators[2]->StopAtMax();
    if (mAnimators[3])
        mAnimators[3]->PlayAuto(1.0f);
    if (mAnimators[4])
        mAnimators[4]->Stop(99.0f);
    if (mAnimators[5])
        mAnimators[5]->Stop(1.0f);
    if (mAnimators[6])
        mAnimators[6]->Stop(99.0f);
    if (mAnimators[7])
        mAnimators[7]->Stop(1.0f);
}

// NON_MATCHING: instruction scheduling only: the energy sum and the clamped total are computed
// later than in the original, so a few loads and stores are ordered differently. The computed
// values are identical.
void MotorcycleGaugePart::update() {
    mFlags &= 0xf8;

    MotorcycleMgr* mgr = MotorcycleMgr::instance();
    if (!mgr)
        return;

    const f32 progress = mgr->getEnergy() / 1000.0f;
    const f32 meterFrameSize = static_cast<f32>(mAnimators[1]->GetFrameSize());
    const f32 energy = mgr->getEnergy();
    const f32 extraEmpty = mgr->calcMotorcycleEnergyWithExtraItem(sead::SafeString::cEmptyString);
    const f32 holdingFrameSize = static_cast<f32>(mAnimators[5]->GetFrameSize());

    PlayerCarryBoxMgr* carry_box = PlayerCarryBoxMgr::instance();
    const sead::SafeString* itemName = &sead::SafeString::cEmptyString;
    if (carry_box && carry_box->getNumItems() <= 4)
        itemName = &mName;
    const f32 extra = mgr->calcMotorcycleEnergyWithExtraItem(*itemName);

    const f32 totalEnergy = sead::Mathf::clampMax(energy + extraEmpty, 1000.0f);
    const f32 energy2 = mgr->getEnergy();
    const f32 meterTarget = progress * meterFrameSize;
    const f32 cursorFrameSize = static_cast<f32>(mAnimators[5]->GetFrameSize());

    if (mAnimators[1]) {
        mAnimators[1]->Stop(meterTarget);
        if (meterTarget <= 20.0f && mDisplayedValue > 20.0f)
            mFlags |= Flag_EnergyWarning;
        mDisplayedValue = meterTarget;
    }

    if (mAnimators[2]) {
        if (progress == 0.0f) {
            if (mAnimators[2]->mFrame == static_cast<f32>(mAnimators[2]->GetFrameSize())) {
                mAnimators[2]->Play(eui::Animator::PlayType::Once, -1.0f);
                mFlags |= Flag_GasOffPlayed;
            }
        } else if (mAnimators[2]->mFrame == 0.0f) {
            mAnimators[2]->Play(eui::Animator::PlayType::Once, 1.0f);
        }
    }

    const f32 holdingTarget = holdingFrameSize * (totalEnergy / 1000.0f);
    if (mAnimators[4] && mAnimators[5]) {
        if (meterTarget == holdingTarget) {
            mAnimators[4]->Stop(99.0f);
            mAnimators[5]->Stop(1.0f);
        } else {
            mAnimators[4]->Stop(meterTarget);
            mAnimators[5]->Stop(holdingTarget);
        }
    }

    if (mAnimators[6] && mAnimators[7]) {
        const f32 cursorTarget =
            cursorFrameSize * (sead::Mathf::clampMax(extra + energy2, 1000.0f) / 1000.0f);
        if (holdingTarget == cursorTarget) {
            mAnimators[6]->Stop(99.0f);
            mAnimators[7]->Stop(1.0f);
        } else {
            mAnimators[6]->Stop(holdingTarget);
            mAnimators[7]->Stop(cursorTarget);
        }
    }
}

// NON_MATCHING: instruction scheduling only: the store of the updated displayed value and the
// flag update are ordered differently from the original (the value is reloaded after the animation
// stop here as well), and one animator frame value is hoisted out of the branch. The computed
// values are identical.
void MotorcycleGaugePart::updateEnergy() {
    mFlags &= 0xf8;

    MotorcycleMgr* mgr = MotorcycleMgr::instance();
    if (!mgr)
        return;

    const f32 progress = mgr->getEnergy() / 1000.0f;

    if (mAnimators[1]) {
        const f32 meterTarget = progress * static_cast<f32>(mAnimators[1]->GetFrameSize());
        if (mDisplayedValue > 20.0f && meterTarget <= 20.0f)
            mFlags |= Flag_EnergyWarning;

        const f32 next = mDisplayedValue + 1.0f;
        if (next < meterTarget) {
            mAnimators[1]->Stop(next);
            mFlags |= Flag_EnergyIncreased;
            mDisplayedValue = mDisplayedValue + 1.0f;
        } else {
            mAnimators[1]->Stop(meterTarget);
            mDisplayedValue = meterTarget;
        }
    }

    if (mAnimators[2]) {
        if (progress == 0.0f) {
            if (mAnimators[2]->mFrame == static_cast<f32>(mAnimators[2]->GetFrameSize())) {
                mAnimators[2]->Play(eui::Animator::PlayType::Once, -1.0f);
                mFlags |= Flag_GasOffPlayed;
            }
        } else if (mAnimators[2]->mFrame == 0.0f) {
            mAnimators[2]->Play(eui::Animator::PlayType::Once, 1.0f);
        }
    }
}

void MotorcycleGaugePart::startOpenOrClose(bool open) {
    if (open)
        mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
    else
        mLayout->startAnimCloseImpl_(false, true);
}

void MotorcycleGaugePart::syncEnergyAnim() {
    if (mAnimators[4])
        mAnimators[4]->Stop(mAnimators[1]->mFrame);

    if (mAnimators[5])
        mAnimators[5]->Stop(MotorcycleMgr::instance()->getEnergy() / 1000.0f *
                            static_cast<f32>(mAnimators[1]->GetFrameSize()));
}

f32 MotorcycleGaugePart::getAnimFrame(s32 index) const {
    return mAnimators[index]->mFrame;
}

bool MotorcycleGaugePart::isAnimAtEnd(s32 index) const {
    return mAnimators[index]->mFrame == static_cast<f32>(mAnimators[index]->GetFrameSize());
}

bool MotorcycleGaugePart::isAnimAtStart(s32 index) const {
    return mAnimators[index]->mFrame == 0.0f;
}

void MotorcycleGaugePart::setAnimFrame(s32 index, f32 frame) {
    mAnimators[index]->mFrame = frame;
}

void MotorcycleGaugePart::setPanePos(const sead::Vector2f& pos) {
    const f32 x = pos.x;
    const f32 y = pos.y;
    mLayout->GetPane()->SetPosition({x, y, 0.0f});
}

void MotorcycleGaugePart::playAnimFromCurrent(s32 index, f32 rate) {
    mAnimators[index]->PlayFromCurrent(eui::Animator::PlayType::Once, rate);
}

void MotorcycleGaugePart::resetDisplayedValue() {
    mDisplayedValue = 100.0f;
}

void MotorcycleGaugePart::resetHoldingAnim() {
    if (mAnimators[4])
        mAnimators[4]->Stop(99.0f);
    if (mAnimators[5])
        mAnimators[5]->Stop(1.0f);
}

void MotorcycleGaugePart::resetCursorAnim() {
    if (mAnimators[6])
        mAnimators[6]->Stop(99.0f);
    if (mAnimators[7])
        mAnimators[7]->Stop(1.0f);
}

void MotorcycleGaugePart::setEnergyAnimFrames(f32 frame) {
    if (mAnimators[4] && mAnimators[5]) {
        mAnimators[4]->Stop(mAnimators[1]->mFrame);
        mAnimators[5]->Stop(frame);
    }
}

void MotorcycleGaugePart::updateEnergyGauge() {
    MotorcycleMgr* mgr = MotorcycleMgr::instance();
    if (!mgr)
        return;

    const f32 energy = mgr->getEnergy();

    if (mAnimators[1]) {
        if (mDisplayedValue < 0.0f) {
            mAnimators[1]->StopAtMax();
            mDisplayedValue = 100.0f;
        } else {
            mAnimators[1]->Stop(mDisplayedValue);
            mFlags |= Flag_EnergyIncreased;
        }
    }

    if (mAnimators[2]) {
        if (energy / 1000.0f == 0.0f)
            mAnimators[2]->StopAtMin();
        else
            mAnimators[2]->StopAtMax();
    }

    setPanePos(sead::Vector2f::zero);
}

}  // namespace uking::ui
