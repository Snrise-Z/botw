#pragma once

#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
}

namespace eui {

class ButtonGroup;
class LayoutEx;

/// A button that turns itself off as soon as it is tapped.
class TapButton : public AnimButton {
public:
    ~TapButton() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    void On() override;
    void Off() override;
    bool ProcessDown() override;
    void FinishDown() override;
    void ForceOff() override;

    /// Builds a tap button from the pane's "TapButtonAnim" user data and links it into the group.
    static void CreateTapButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group);
};
KSYS_CHECK_SIZE_NX150(TapButton, 0x68);

}  // namespace eui
