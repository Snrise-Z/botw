#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Pane;
}

namespace eui {
class LayoutEx;
}

namespace uking::ui {

/// The bow charge and arrow count indicator shown on the main screen.
class MainScreenArrowPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit MainScreenArrowPart(eui::LayoutEx* owner);
    ~MainScreenArrowPart() override;

    virtual void init();
    virtual void update();
    void updateBowChargeAndArrowCountAnims();
    virtual void onOpenStart() override;

    /// Sets the number of arrows shown by the part.
    void setArrowCount(s32 count);

    /// Returns the "number off" animation to its first frame.
    void resetNumOffAnim();

private:
    eui::Animator* mDisableAnimator = nullptr;  // 0x130
    eui::Animator* mZoomAnimator = nullptr;     // 0x138
    eui::Animator* mInValidAnimator = nullptr;  // 0x140
    eui::Animator* mNumOffAnimator = nullptr;   // 0x148
    eui::Animator* mGanonAnimator = nullptr;    // 0x150
    nn::ui2d::Pane* mCapturePane = nullptr;     // 0x158
};
KSYS_CHECK_SIZE_NX150(MainScreenArrowPart, 0x160);

}  // namespace uking::ui
