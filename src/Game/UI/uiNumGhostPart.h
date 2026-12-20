#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class TextBox;
}  // namespace nn::ui2d

namespace uking::ui {

/// Shows a "ghost" number next to a counter: the difference the counter is about to receive
/// (e.g. the rupees the player is about to spend or gain).
class NumGhostPart {
public:
    NumGhostPart();
    virtual ~NumGhostPart();

    void init(eui::LayoutEx* layout, nn::ui2d::TextBox* countTextBox);
    void setFlashAnimator(eui::Animator* anim);
    void setCountDiff(s32 countDiff);
    void update();

    /// Stops the ghost-in animation, hiding the ghost again.
    void resetGhost();

    eui::Animator* getFlashAnimator() const { return mFlashAnimator; }

    /// @return whether the ghost count is positive, i.e. the count is going up.
    bool isPlus() const { return mIsPlus; }

private:
    eui::LayoutEx* mLayout = nullptr;            // 0x08
    nn::ui2d::TextBox* mCountTextBox = nullptr;  // 0x10
    nn::ui2d::TextBox* mGhostTextBox = nullptr;  // 0x18
    eui::Animator* mGhostInAnim = nullptr;       // 0x20
    eui::Animator* mPlusMinusAnim = nullptr;     // 0x28
    eui::Animator* mFlashAnimator = nullptr;     // 0x30
    s32 mCountDiff = 0;                          // 0x38
    bool mIsPlus = false;                        // 0x3c
};
KSYS_CHECK_SIZE_NX150(NumGhostPart, 0x40);

}  // namespace uking::ui
