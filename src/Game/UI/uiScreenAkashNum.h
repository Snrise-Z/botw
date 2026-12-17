#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiNumGhostPart.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace sead {
class Heap;
}

namespace uking::ui {

/// The dungeon clear seal counter screen ("AkashiNum_00"). It counts the number of the divine
/// beasts' seals (the DLC "Akashi" questline) up or down and plays the corresponding number roll.
class ScreenAkashNum : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenAkashNum, ScreenEx)

public:
    ScreenAkashNum();
    ~ScreenAkashNum() override;

    /// Makes the base class's open() overload visible: this screen also declares open().
    using eui::Screen::open;

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;

    /// Opens the screen and shows the counter with the given mode (0 = plain, 1 = count up,
    /// 2 = get demo).
    void appearNum(s32 mode);
    /// Requests the counter to close; @return whether the request was accepted.
    bool disappearNum();
    /// @return whether the counter is still busy.
    bool isBusy();
    /// Sets the counter to the given value for the "get demo" and disables the counting.
    void setupGetDemoMode(s32 count);
    /// Opens the screen unless it is already open, resetting the counter if needed.
    void open();

    virtual void initEnter() override;
    virtual void initRun() override;
    virtual void initLeave() override;
    virtual bool initReceiveMessage(const ksys::Message& message) override;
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
    /// Whether the screen asked for the counter to open and has not finished yet.
    bool mIsActive = false;  // 0x3610
    /// The count that is currently displayed.
    s32 mCurrentCount = 0;  // 0x3614
    /// The count that the roll is counting towards.
    s32 mTargetCount = 0;        // 0x3618
    DurationTimer mTimer{1.0f};  // 0x361c
    /// The way the counter was opened; see the values used by appearNum().
    s32 mMode = -1;           // 0x3634
    NumGhostPart mGhostPart;  // 0x3638
};
KSYS_CHECK_SIZE_NX150(ScreenAkashNum, 0x3678);

}  // namespace uking::ui
