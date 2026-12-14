#pragma once

#include "KingSystem/System/UI/euiCheckKeepButton.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// A check-keep button that only reacts to a double touch.
class TwoTouchCheckKeepButton : public CheckKeepButton {
public:
    TwoTouchCheckKeepButton();
    TwoTouchCheckKeepButton(const TwoTouchCheckKeepButton& other, LayoutEx* layout,
                            sead::Heap* heap);
    ~TwoTouchCheckKeepButton() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(CheckKeepButton)

    bool HitTest(const sead::Vector2f& pos) const override;
    void ActivateByBoxCursor() override;
    void InactivateByBoxCursor() override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    bool ProcessCancel() override;
    void StartDown() override;
    bool UpdateDown() override;
    void FinishDown() override;
    void StartCancel() override;

private:
    u8 _78[0x18];  // 0x78
};
KSYS_CHECK_SIZE_NX150(TwoTouchCheckKeepButton, 0x90);

}  // namespace eui
