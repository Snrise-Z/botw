#pragma once

#include <math/seadVector.h>
#include "KingSystem/System/UI/euiAnimatorSet.h"
#include "KingSystem/System/UI/euiCheckKeepButton.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

class LayoutEx;
class Animator;

/// A check-keep button that keeps a second animation set for the second touch and swaps to it
/// while it is held through the box cursor's on/off state.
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
    bool UpdateCancel() override;
    void FinishCancel() override;

private:
    AnimatorSet* mAnimatorSetDefault = nullptr;   // 0x78
    AnimatorSet* mAnimatorSetTwoTouch = nullptr;  // 0x80
    bool mTwoTouchActive = false;                 // 0x88
};
KSYS_CHECK_SIZE_NX150(TwoTouchCheckKeepButton, 0x90);

}  // namespace eui
