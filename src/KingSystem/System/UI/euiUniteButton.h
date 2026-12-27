#pragma once

#include <math/seadVector.h>
#include <prim/seadEnum.h>
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {

/// A button whose appearance is driven by a named animation.
class UniteButton : public AnimButton {
public:
    /// The kind of behaviour the button has.
    SEAD_ENUM(ButtonType, CheckButton, CheckKeepButton, DecisionButton, DragButton, NormalButton,
              SelectButton)

    UniteButton();
    UniteButton(const UniteButton& other, LayoutEx* layout, sead::Heap* heap);
    ~UniteButton() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(AnimButton)

    void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    bool HitTest(const sead::Vector2f& pos) const override;
    void StartDrag(const sead::Vector2f& pos) override;
    void UpdateDrag(const sead::Vector2f* pos) override;
    void FinishDrag(const sead::Vector2f* pos) override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    virtual void Uncheck();

    bool ProcessOn() override;
    bool ProcessOff() override;
    bool ProcessCancel() override;
    bool UpdateDown() override;
    bool UpdateCancel() override;
    void StartOn() override;
    void StartDown() override;
    void FinishDown() override;
    void StartCancel() override;
    void FinishCancel() override;

    void SetButtonType(ButtonType type);
    void ForceSetChecked(bool checked);
    bool isChecked() const { return mChecked; }

private:
    Animator* mAnimatorCheck;          // 0x68
    Animator* mAnimatorDrag;           // 0x70
    sead::Vector2f mDragStartPos;      // 0x78
    sead::Vector2f mDragStartPanePos;  // 0x80
    friend class Screen;

    u8 mButtonType;  // 0x88
    bool mChecked;   // 0x89
    bool mDragX;     // 0x8a
    bool mDragY;     // 0x8b
};
KSYS_CHECK_SIZE_NX150(UniteButton, 0x90);

}  // namespace eui
