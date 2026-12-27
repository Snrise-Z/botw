#include "Game/UI/uiScreenChallengeWin.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/Quest/qstQuest.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

f32 getChallengeWinDelaySeconds();

bool ScreenChallengeWin::openWithQuestName(const ksys::qst::Quest* quest) {
    if (!quest || !mChallengeLayout)
        return false;

    quest->formatMessageFileName(&mMessageFile);
    quest->formatQLNameKey(&mQuestNameKey);
    eui::MessageString message;
    getMessage(mMessageFile, mQuestNameKey, message);
    setWidgetString_0(mChallengeLayout, "T_Name_00", message);
    initDurationTimerSeconds(&mTimer, getChallengeWinDelaySeconds());

    if (mCheckAnimator) {
        if (mShowCheck)
            mCheckAnimator->StopAtMax();
        else
            mCheckAnimator->StopAtMin();
    }
    mShowCheck = false;
    open(static_cast<OpenOption>(1));
    return true;
}

const char* ScreenChallengeWin::getLayoutName_() const {
    return "ChallengeWin_00";
}

void ScreenChallengeWin::initializeImpl(sead::Heap* heap) {
    mChallengeLayout = findPartsLayout_("Pa_ChallengeWin_00");
    if (!mChallengeLayout)
        return;

    mCheckAnimator = mChallengeLayout->tryCreateAnimatorAuto("Check", false);
    if (mCheckAnimator)
        mCheckAnimator->StopAtMin();
    mGuideOffAnimator = mChallengeLayout->createAnimatorAuto("GuideOff", false);
    if (mGuideOffAnimator)
        mGuideOffAnimator->StopAtMin();
}

}  // namespace uking::ui
