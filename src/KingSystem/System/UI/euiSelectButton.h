#pragma once

#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// A button that highlights and selects an entry.
class SelectButton : public AnimButton {
public:
    SelectButton() = default;
    SelectButton(const SelectButton& other, LayoutEx* layout, sead::Heap* heap);
    ~SelectButton() override = default;

    NN_RUNTIME_TYPEINFO(AnimButton)

    const char* getClassName() const override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    bool HitTest(const sead::Vector2f& pos) const override;
    bool ProcessOn() override;
    bool ProcessOff() override;
    void StartCancel() override;
    bool UpdateCancel() override;
    bool ProcessCancel() override;
    void FinishDown() override;
    void FinishCancel() override;
};
KSYS_CHECK_SIZE_NX150(SelectButton, 0x68);

}  // namespace eui
