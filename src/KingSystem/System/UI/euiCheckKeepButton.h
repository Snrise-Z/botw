#pragma once

#include <nn/font/font_Util.h>
#include "KingSystem/System/UI/euiCheckButton.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// A check button whose checked state is kept until Uncheck() is called.
class CheckKeepButton : public CheckButton {
public:
    CheckKeepButton() = default;
    CheckKeepButton(const CheckKeepButton& other, LayoutEx* layout, sead::Heap* heap);
    ~CheckKeepButton() override = default;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(CheckButton)

    virtual void Uncheck();
    void StartDown() override;
};
KSYS_CHECK_SIZE_NX150(CheckKeepButton, 0x78);

}  // namespace eui
