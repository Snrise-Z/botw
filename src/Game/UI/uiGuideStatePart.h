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

    /// A bound arrow's open state takes precedence over its supplied direction flag.
    void updateFromLayouts(bool prev, bool next);
    /// Shows the state for the previous or next page.
    void setPrevNextState(bool prev, bool next);

private:
    eui::LayoutEx* mLayout = nullptr;      // 0x08
    eui::Animator* mAnimator = nullptr;    // 0x10
    bool mHasDirection = false;            // 0x18
    eui::LayoutEx* mLeftArrow = nullptr;   // 0x20
    eui::LayoutEx* mRightArrow = nullptr;  // 0x28
};
KSYS_CHECK_SIZE_NX150(GuideStatePart, 0x30);

}  // namespace uking::ui
