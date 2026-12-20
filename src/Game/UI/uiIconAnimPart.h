#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class UniteButton;
}  // namespace eui

namespace uking::ui {

/// The icon of one of the pause menu's category tabs, together with the button that it animates.
class IconAnimPart {
public:
    IconAnimPart();
    virtual ~IconAnimPart();

    /// Binds the part to @a button and builds the button's "Icon" animator.
    void init(eui::UniteButton* button);

    /// Sets the animator to the given frame.
    void setFrame(s32 frame);

    /// Plays the check animation forwards (@a checked) or backwards.
    void forceSetChecked(bool checked);
    /// Plays the disable animation.
    void playDisableAnim(bool disable);
    /// @return whether the check animation is at its checked end.
    bool isChecked() const;

private:
    eui::UniteButton* mButton = nullptr;  // 0x08
    eui::Animator* mAnimator = nullptr;   // 0x10
};
KSYS_CHECK_SIZE_NX150(IconAnimPart, 0x18);

}  // namespace uking::ui
