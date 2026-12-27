#pragma once

#include "Game/UI/uiCountSoundLinkEventPairMaybe.h"
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiNumGhostPart.h"
#include "Game/UI/uiScreenEx.h"

namespace uking::ui {

/// The monster shop's currency counter. It can stay open or close after a roll.
class ScreenMamoNum : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMamoNum, ScreenEx)

public:
    ScreenMamoNum();
    ~ScreenMamoNum() override;

    void openMamoCounter(s32 mode);
    /// Returns false if closing is deferred or the counter is already in timed mode.
    bool closeOrDefer();

    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;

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
    };

    void selectOpenState(s32 mode);

    s32 mCurrentCount = 0;                          // 0x3610
    s32 mTargetCount = 0;                           // 0x3614
    DurationTimer mTimer{1.0f};                     // 0x3618
    s32 mMode = Mode_Closed;                        // 0x3630
    NumGhostPart mGhostPart;                        // 0x3638
    CountSoundLinkEventPairMaybe mSoundLinkEvents;  // 0x3678
};
KSYS_CHECK_SIZE_NX150(ScreenMamoNum, 0x36d0);

}  // namespace uking::ui
