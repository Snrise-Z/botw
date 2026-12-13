#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiUniteButton.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// A part whose appearance is driven by a "Pattern" animation.
class PatternAnimPart {
public:
    PatternAnimPart();
    virtual ~PatternAnimPart();

    void init(eui::UniteButton* button);
    void setFrame(u32 frame);
    eui::LayoutEx* getButtonLayout() const;
    void setButtonType(u32 type);
    void setButtonActive(bool active);
    void forceSetChecked(bool checked);

private:
    eui::UniteButton* mButton = nullptr;  // 0x08
    eui::Animator* mAnimator = nullptr;   // 0x10
};
KSYS_CHECK_SIZE_NX150(PatternAnimPart, 0x18);

}  // namespace uking::ui
