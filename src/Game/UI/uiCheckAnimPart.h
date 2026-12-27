#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Pane;
}

namespace uking::ui {

/// A parts layout together with the "Check" animation used to reveal it.
class CheckAnimPart {
public:
    CheckAnimPart();
    virtual ~CheckAnimPart();

    void init(eui::LayoutEx* layout);

    void startOpenAnim(bool animate);
    void startCloseAnim(bool animate);
    bool isOpen() const;
    bool isRootPaneChildOf(const nn::ui2d::Pane* pane) const;

    /// The checked state is the first frame of the Check animation.
    void setCheckAnim(bool checked, bool animate);

private:
    eui::LayoutEx* mLayout = nullptr;    // 0x08
    eui::Animator* mAnimator = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(CheckAnimPart, 0x18);

}  // namespace uking::ui
