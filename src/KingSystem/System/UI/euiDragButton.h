#pragma once

#include <math/seadVector.h>
#include "KingSystem/System/UI/euiSelectButton.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

/// A button that drags the pane it belongs to.
class DragButton : public SelectButton {
public:
    DragButton();
    ~DragButton() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(SelectButton)

    void Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    void StartDrag(const sead::Vector2f& pos) override;
    void UpdateDrag(const sead::Vector2f* pos) override;
    void FinishDrag(const sead::Vector2f* pos) override;
    void BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) override;
    void StartCancel() override;
    void FinishCancel() override;

private:
    nn::ui2d::Pane* mPane;             // 0x68
    sead::Vector2f mDragStartPos;      // 0x70
    sead::Vector2f mDragStartPanePos;  // 0x78
    bool mDragX;                       // 0x80
    bool mDragY;                       // 0x81
};
KSYS_CHECK_SIZE_NX150(DragButton, 0x88);

}  // namespace eui
