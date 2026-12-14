#pragma once

#include "KingSystem/System/UI/euiAnimButton.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
}

namespace eui {

class Animator;
class ButtonGroup;
class LayoutEx;

/// A button that turns itself off when pressed while it is in the on/off state.
class HoverButton : public AnimButton {
public:
    ~HoverButton() override = default;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    void Down() override;

    void Initialize(sead::Heap* heap, nn::ui2d::Pane* pane, Animator* animator, LayoutEx* layout);
    static void CreateHoverButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group);
};
KSYS_CHECK_SIZE_NX150(HoverButton, 0x68);

}  // namespace eui
