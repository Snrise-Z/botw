#pragma once

#include <nn/font/font_Util.h>
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// A button that transitions between its on and off states as soon as the state is processed.
class DecisionButton : public AnimButton {
public:
    DecisionButton() { mFlags |= Flag_DecisionButton; }
    DecisionButton(const DecisionButton& other, LayoutEx* layout, sead::Heap* heap);
    ~DecisionButton() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    bool ProcessOn() override;
    bool ProcessOff() override;
    void FinishDown() override;
};
KSYS_CHECK_SIZE_NX150(DecisionButton, 0x68);

}  // namespace eui
