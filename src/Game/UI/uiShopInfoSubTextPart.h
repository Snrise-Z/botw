#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
}

namespace uking::ui {

/// A line of the shop info screen's secondary text, made up of a number and a state animation.
class ShopInfoSubTextPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit ShopInfoSubTextPart(eui::LayoutEx* owner);
    ~ShopInfoSubTextPart() override;

    void init();
    /// Writes @a value into the part's number widget and moves its state animation to @a state.
    void setNumTextAndState(s32 value, u32 state);
    /// Moves the part's state animation to its second frame.
    void setStateFrame2();

private:
    eui::Animator* mStateAnimator = nullptr;  // 0x130
};
KSYS_CHECK_SIZE_NX150(ShopInfoSubTextPart, 0x138);

}  // namespace uking::ui
