#pragma once

#include <nn/font/font_Util.h>
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

/// A button that toggles its checked state every time it is pressed.
class CheckButton : public AnimButton {
public:
    CheckButton() : AnimButton() {
        mChecked = false;
        mCheckEnabled = true;
        mAnimatorCheck = nullptr;
    }
    CheckButton(const CheckButton& other, LayoutEx* layout, sead::Heap* heap);
    ~CheckButton() override = default;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    void StartDown() override;
    bool UpdateDown() override;

protected:
    bool mChecked;             // 0x68
    bool mCheckEnabled;        // 0x69
    u8 _6a[6];                 // 0x6a
    Animator* mAnimatorCheck;  // 0x70
};
KSYS_CHECK_SIZE_NX150(CheckButton, 0x78);

}  // namespace eui
