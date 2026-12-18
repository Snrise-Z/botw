#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// A parts layout together with the "Check" animation used to reveal it.
class CheckAnimPart {
public:
    CheckAnimPart();
    virtual ~CheckAnimPart();

    void init(eui::LayoutEx* layout);

    /// Plays the part's open animation. @a immediate skips straight to the open state.
    void startOpenAnim(bool immediate);
    /// Plays the part's check animation forwards (@a checked) or backwards, or stops it
    /// immediately when @a immediate is set.
    void setCheckAnim(bool checked, bool immediate);

private:
    eui::LayoutEx* mLayout = nullptr;    // 0x08
    eui::Animator* mAnimator = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(CheckAnimPart, 0x18);

}  // namespace uking::ui
