#pragma once

#include <nn/font/font_Util.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// A row of the shop info panel: its number text and the animation that shows the row's state.
class ShopInfoSubTextPart : public PartBase {
    NN_RUNTIME_TYPEINFO(PartBase)

public:
    explicit ShopInfoSubTextPart(eui::LayoutEx* owner);
    ~ShopInfoSubTextPart() override;

    void init();

    /// Sets the row's number text and the frame of its state animation.
    void setNumTextAndState(s32 number, u32 state);
    /// Stops the state animation at frame 2.
    void setStateFrame2();

private:
    eui::Animator* mStateAnimator = nullptr;  // 0x130
};
KSYS_CHECK_SIZE_NX150(ShopInfoSubTextPart, 0x138);

}  // namespace uking::ui
