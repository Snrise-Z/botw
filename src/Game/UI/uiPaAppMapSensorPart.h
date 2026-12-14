#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
class MessageString;
}  // namespace eui

namespace uking::ui {

/// The Sheikah Sensor widget shown on the map app. It displays the current search target and
/// plays the sensor's demo animations.
class PaAppMapSensorPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit PaAppMapSensorPart(eui::LayoutEx* owner);
    ~PaAppMapSensorPart() override;

    virtual void init();

    /// Refreshes the sensor's animations to match the current search mode.
    void refreshSensorDisplay();

    /// Updates the search target name and the sensor's level/mode animations.
    void updateSensorLevelAndModeAnims();

    /// Resets the part to its default state.
    void resetDemoState();

    /// Sets the Sheikah Sensor's search mode.
    void setSearchMode(s32 mode);

    /// Updates the text that shows the search target's name.
    [[gnu::noinline]] void updateTargetNameText(s32 skip);

    /// Switches the part to the given demo mode.
    void setDemoMode(s32 mode);

    /// Starts the demo step animation for the given step.
    void startDemoStepAnim(s32 step);

    /// Plays the demo animation for the given step at @a frame.
    void playDemoAnim(s32 step, f32 frame);

    /// Sets the item name and description widgets for the given search mode.
    void setSensorItemTexts(s32 mode);

    /// @return whether the demo animation for the given step has finished playing.
    bool isDemoAnimEnd(s32 step);

    /// Closes the demo once the close animation has finished.
    void updateDemoClose(s32 step);

    void onOpenStart() override;
    void onScreenOpenStart() override;
    void onScreenCloseEnd() override;

private:
    /// The animation names and other settings used by the part.
    struct Names {
        /// A shared animation-defaults block that the original static initializer fills with f32
        /// values and FLT_MAX sentinels (identical across the UI parts using this layout). No
        /// decompiled code reads it, so it stays opaque.
        u8 _0[0x148];

        u32 mAnimNameCount;              // 0x148
        sead::SafeString* mAnimNamePtr;  // 0x150
        sead::SafeString mAnimName0;     // 0x158
        sead::SafeString mAnimName1;     // 0x168
        sead::SafeString mAnimName2;     // 0x178
        sead::SafeString mAnimName3;     // 0x188
        sead::SafeString mAnimName4;     // 0x198
    };

    void createAnimators();

    /// @return the animation name with the given index, or the first name if out of range.
    static const sead::SafeString& getAnimName(s32 index);

    KSYS_VISIBILITY_HIDDEN static Names sNames;

    /// The part's demo mode. 2 is the default (non-demo) mode.
    u32 mMode = 2;                  // 0x130
    bool mDemoMoveStarted = false;  // 0x134

    eui::Animator* mAnimBorn = nullptr;        // 0x138
    eui::Animator* mAnimBornLoop = nullptr;    // 0x140
    eui::Animator* mAnimBornMove = nullptr;    // 0x148
    eui::Animator* mAnimIconChange = nullptr;  // 0x150
    eui::Animator* mAnimBornBg = nullptr;      // 0x158
};
KSYS_CHECK_SIZE_NX150(PaAppMapSensorPart, 0x160);

inline const sead::SafeString& PaAppMapSensorPart::getAnimName(s32 index) {
    if (index > 0 && index < sNames.mAnimNameCount)
        return sNames.mAnimNamePtr[index];
    return sNames.mAnimNamePtr[0];
}

}  // namespace uking::ui
