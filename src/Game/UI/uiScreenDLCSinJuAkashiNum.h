#pragma once

#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiNumGhostPart.h"
#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// Displays the number of emblems obtained for one of the four Champions.
class ScreenDLCSinJuAkashiNum : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenDLCSinJuAkashiNum, ScreenEx)

public:
    ScreenDLCSinJuAkashiNum();
    ~ScreenDLCSinJuAkashiNum() override;

    const char* getLayoutName_() const override;
    void onOpenEnd() override;
    void onCloseStart() override;

    s32 getHeroSealCountForCurrentChampion() const;

    virtual void waitEnter();
    virtual void waitRun();
    virtual void waitLeave();
    virtual bool waitReceiveMessage(const ksys::Message& message);
    virtual void numCountEnter();
    virtual void numCountRun();
    virtual void numCountLeave();
    virtual bool numCountReceiveMessage(const ksys::Message& message);
    virtual void appearCountEnter();
    virtual void appearCountRun();
    virtual void appearCountLeave();
    virtual bool appearCountReceiveMessage(const ksys::Message& message);

private:
    enum Mode : s32 {
        Mode_Closed = -1,
        Mode_Normal = 0,
        Mode_Timed = 1,
        Mode_GetDemo = 2,
    };

    bool mOpenRequested = false;  // 0x3610
    s32 mCurrentCount = 0;        // 0x3614
    /// Last count read from the pouch, distinct from the target during a get demo.
    s32 mLastItemCount = 0;                     // 0x3618
    s32 mTargetCount = 0;                       // 0x361c
    DurationTimer mTimer{1.0f};                 // 0x3620
    s32 mMode = Mode_Closed;                    // 0x3638
    NumGhostPart mGhostPart;                    // 0x3640
    eui::Animator* mPatternAnimator = nullptr;  // 0x3680
    u32 mRelicPattern = 0;                      // 0x3688
};
KSYS_CHECK_SIZE_NX150(ScreenDLCSinJuAkashiNum, 0x3690);

}  // namespace uking::ui
