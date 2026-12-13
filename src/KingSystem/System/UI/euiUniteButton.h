#pragma once

#include "KingSystem/System/UI/euiAnimButton.h"

namespace eui {

/// A button whose appearance is driven by a named animation.
class UniteButton : public AnimButton {
public:
    enum class ButtonType : u64;

    void SetButtonType(ButtonType type);
    void ForceSetChecked(bool checked);
};

}  // namespace eui
