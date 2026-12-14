#pragma once

#include <math/seadVector.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiAnimatorSet.h"
#include "KingSystem/System/UI/euiButtonBase.h"
#include "KingSystem/Utils/Types.h"
#include "nn/ui2d/ui2d_ControlSrc.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
}

namespace eui {

/// A button with animation support.
class AnimButton : public ButtonBase {
public:
    AnimButton();
    virtual ~AnimButton();

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ButtonBase)

    void Down() override;
    void ForceOff() override;
    void ForceOn() override;
    void ForceDown() override;
    bool ProcessOn() override;
    bool ProcessOff() override;
    bool ProcessCancel() override;
    bool UpdateOn() override;
    bool UpdateOff() override;
    bool UpdateDown() override;
    void StartOn() override;
    void StartOff() override;
    void StartDown() override;
    void FinishDown() override;
    void ChangeState(State state) override;
    void ForceChangeState(State state) override;

    virtual void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout);
    virtual bool HitTest(const sead::Vector2f& pos) const;
    virtual void StartDrag(const sead::Vector2f& pos);
    virtual void UpdateDrag(const sead::Vector2f* pos);
    virtual void FinishDrag(const sead::Vector2f* pos);
    virtual void PlayDisableAnim(bool replay);
    virtual void SetDisableAnimDirect(bool disabled);
    virtual void ActivateByBoxCursor();
    virtual void InactivateByBoxCursor();
    virtual void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout);

    bool IsPlayDisableAnim() const;
    Animator* SelectStateAnim(s32 index);
    void SetTouch(bool touch);
    void DownOff(bool off);
    void CloneImpl_(const AnimButton& other, LayoutEx* layout, sead::Heap* heap);

    /// The pane driven by the box cursor when this button is its decided node.
    nn::ui2d::Pane* getCursorPane() const { return mCursorPane; }

protected:
    AnimatorSet* mAnimatorSet;    // 0x48
    Animator* _50;                // 0x50
    nn::ui2d::Pane* mPane;        // 0x58
    nn::ui2d::Pane* mCursorPane;  // 0x60
};
KSYS_CHECK_SIZE_NX150(AnimButton, 0x68);

}  // namespace eui
