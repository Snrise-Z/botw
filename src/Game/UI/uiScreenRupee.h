#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>
#include "Game/UI/uiCountSoundLinkEventPairMaybe.h"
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

/// The rupee counter screen ("Rupee_00"). It shows the player's rupees and rolls the displayed
/// number up or down when rupees are gained or spent. While another counter screen is open the
/// screen temporarily hides its parts.
class ScreenRupee : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenRupee, ScreenEx)

public:
    ScreenRupee();
    ~ScreenRupee() override;

    const char* getLayoutName_() const override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;
    void onOpenStart() override;
    void onOpenEnd() override;
    void onCloseStart() override;

    /// Switches the screen to the given count mode (the new value of mMode): mode 0 resets the
    /// screen to the mini-game total, mode 3 rolls the displayed count towards the current rupee
    /// count, mode 1 shows the current rupee count, and mode 2 waits for a roll to finish.
    void requestCountScreenMode(s32 mode);
    /// Moves the state machine to the state that matches the given count mode.
    void changeCountScreenState(s32 mode);
    /// Requests the screen to disappear. Unless @a immediate is set, the screen waits for an
    /// ongoing roll to finish first. @return whether the request was accepted.
    bool requestDisappear(bool immediate);
    /// @return whether the count is still rolling towards its target.
    bool isAddingRupee();
    /// Once the open animation has finished, copies the current rupee count into the display
    /// and closes the screen.
    void syncCountAndClose();
    /// Makes the screen appear and start rolling the displayed count.
    void requestCountMode();

    virtual void initEnter() override;
    virtual void initRun() override;
    virtual void initLeave() override;
    virtual bool initReceiveMessage(const ksys::Message& message) override;
    virtual void waitEnter();
    virtual void waitRun();
    virtual void waitLeave();
    virtual bool waitReceiveMessage(const ksys::Message& message);
    virtual void addRupeeEnter();
    virtual void addRupeeRun();
    virtual void addRupeeLeave();
    virtual bool addRupeeReceiveMessage(const ksys::Message& message);
    virtual void appearCountEnter();
    virtual void appearCountRun();
    virtual void appearCountLeave();
    virtual bool appearCountReceiveMessage(const ksys::Message& message);
    virtual void tempHiddenEnter();
    virtual void tempHiddenRun();
    virtual void tempHiddenLeave();
    virtual bool tempHiddenReceiveMessage(const ksys::Message& message);

private:
    /// Whether the screen asked for the counter to appear and has not finished yet.
    bool mIsActive = false;  // 0x3610
    /// The count that is currently displayed.
    s32 mCurrentCount = 0;  // 0x3614
    /// The count that the roll is counting towards.
    s32 mTargetCount = 0;        // 0x3618
    DurationTimer mTimer{1.0f};  // 0x361c
    /// The count mode the screen is currently in; see requestCountScreenMode().
    s32 mMode = 4;                                  // 0x3634
    NumGhostPart mGhostPart;                        // 0x3638
    CountSoundLinkEventPairMaybe mSoundLinkEvents;  // 0x3678
    sead::CriticalSection mCriticalSection;         // 0x36d0
};
KSYS_CHECK_SIZE_NX150(ScreenRupee, 0x3710);

}  // namespace uking::ui
