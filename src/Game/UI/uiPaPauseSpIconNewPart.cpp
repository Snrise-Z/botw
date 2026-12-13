#include "Game/UI/uiPaPauseSpIconNewPart.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

PaPauseSpIconNewPart::PaPauseSpIconNewPart(eui::LayoutEx* owner) : PartBase(owner) {}

PaPauseSpIconNewPart::~PaPauseSpIconNewPart() {
    mStateAnims.freeBuffer();
}

void PaPauseSpIconNewPart::init(sead::Heap* heap) {
    mLevelAnim = mLayout->createAnimatorAuto("Level", false);
    mGaugeAnim = mLayout->createAnimatorAuto("Gauge", false);

    mStateAnims.allocBuffer(3, heap);

    sead::FixedSafeString<32> name;
    for (u8 i = 0; i < 3; ++i) {
        name.format("State%d", i + 1);
        mStateAnims.insert(i, mLayout->createAnimatorAuto(name.cstr(), true));

        if (mStateAnims[i])
            mStateAnims[i]->StopAtMin();
    }

    mSpIcon.init(mLayout->findPartsLayout("Pa_SpIcon_02"));
}

void PaPauseSpIconNewPart::setBonus(s32 bonus) {
    if (bonus == -1)
        return;

    f32 frame = -1.0f;
    getBonusIconFrame_0(bonus, &frame);
    mSpIcon.setFrame(frame);

    mBonusId = bonus;

    if (mLevelAnim) {
        s32 level = sead::Mathi::clamp(getBonusLevel(bonus), 0, 3);
        if (level > 0)
            --level;
        mLevelAnim->Stop(static_cast<f32>(level));
    }

    mGaugeLevel = 0;
}

void PaPauseSpIconNewPart::stepGaugeLevelAnim(bool param) {
    if (!mGaugeAnim)
        return;

    const s32 gauge_level = mGaugeLevel;
    const s32 level = sead::Mathi::clamp(getBonusLevel(mBonusId), 0, 3);
    if (gauge_level == level)
        return;

    mGaugeAnim->Stop(static_cast<f32>(mGaugeLevel));

    bool play_to_max = true;
    if (!param) {
        play_to_max = false;
        for (u8 i = 0; i < mGaugeLevel; ++i) {
            if (mStateAnims[i] &&
                mStateAnims[i]->mFrame == static_cast<f32>(mStateAnims[i]->GetFrameSize())) {
                if (mStateAnims[i])
                    mStateAnims[i]->StopAtMin();
                play_to_max = true;
                break;
            }
        }
    }

    eui::Animator* anim = mStateAnims[mGaugeLevel];
    if (anim) {
        if (play_to_max)
            anim->StopAtMax();
        else
            anim->StopAtMin();
    }

    ++mGaugeLevel;
}

void PaPauseSpIconNewPart::clearBonusAndClose() {
    onSetupLayout2(true);
    mBonusId = -1;
    mGaugeLevel = 0;
}

}  // namespace uking::ui
