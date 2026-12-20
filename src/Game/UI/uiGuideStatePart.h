#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The "GuideState" part of one of the pause menu's category tabs: it drives the button guide that
/// tells the player how to move between pouch pages.
class GuideStatePart {
public:
    GuideStatePart();
    virtual ~GuideStatePart();

    /// Binds the part to @a layout and creates its "GuideState" animator.
    void init(eui::LayoutEx* layout);

    /// Sets the parts that show the left and right arrows.
    void setArrowLayouts(eui::LayoutEx* left, eui::LayoutEx* right);

    /// Updates the part from its layouts.
    void updateFromLayouts();
    /// Shows the state for the previous or next page.
    void setPrevNextState(bool prev, bool next);

private:
    eui::LayoutEx* mLayout = nullptr;      // 0x08
    eui::Animator* mAnimator = nullptr;    // 0x10
    bool mFlag = false;                    // 0x18
    u8 _19[7];                             // 0x19
    eui::LayoutEx* mLeftArrow = nullptr;   // 0x20
    eui::LayoutEx* mRightArrow = nullptr;  // 0x28
    u8 _30[8];                             // 0x30
};
KSYS_CHECK_SIZE_NX150(GuideStatePart, 0x38);

}  // namespace uking::ui
