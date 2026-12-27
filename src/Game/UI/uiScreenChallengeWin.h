#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiScreenEx.h"

namespace ksys::qst {
class Quest;
}

namespace uking::ui {

/// The notification that shows a quest's name when a quest step changes.
class ScreenChallengeWin : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenChallengeWin, ScreenEx)

public:
    ScreenChallengeWin();
    ~ScreenChallengeWin() override;

    bool openWithQuestName(const ksys::qst::Quest* quest);
    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;

private:
    eui::LayoutEx* mChallengeLayout;           // 0x3610
    sead::FixedSafeString<256> mMessageFile;   // 0x3618
    sead::FixedSafeString<256> mQuestNameKey;  // 0x3730
    DurationTimer mTimer{1.0f};                // 0x3848
    bool mShowCheck;                           // 0x3860
    eui::Animator* mCheckAnimator;             // 0x3868
    eui::Animator* mGuideOffAnimator;          // 0x3870
};
KSYS_CHECK_SIZE_NX150(ScreenChallengeWin, 0x3878);

}  // namespace uking::ui
