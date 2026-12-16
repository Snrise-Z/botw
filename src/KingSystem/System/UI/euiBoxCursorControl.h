#pragma once

#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include <nn/ui2d/ui2d_ControlSrc.h>
#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiBoxCursorNode.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Pane;
}

namespace eui {

class LayoutEx;
class Screen;

/// Computes the screen-space bounds of the given pane.
void CalcPaneBoundBox(sead::BoundBox2f* box, const nn::ui2d::Pane& pane);

/// A control that drives the box cursor of a screen.
class BoxCursorControl : public ControlBase {
public:
    BoxCursorControl();
    ~BoxCursorControl() override;

    const char* getClassName() const override;
    NN_RUNTIME_TYPEINFO(ControlBase)

    void initialize(const nn::ui2d::ControlSrc& src, LayoutEx* layout);
    void Update(f32) override;

    void updateActiveNode(DrawTarget target);
    void decideNode(bool flag);
    Screen* getActiveNodeScreen();
    bool isEqualActiveNodePartsLayoutName(const sead::SafeStringBase<char>& name) const;

private:
    friend class BoxCursorMgr;

    void setActiveNode_(const BoxCursorNode* node);
    void moveNode_(Direction direction);
    void clearActiveAndReservedActiveNode(const BoxCursorNode* node);
    void selectActiveNode_();
    BoxCursorNode* getNodeByDirection_(Direction direction);

    nn::ui2d::Pane* mTopLeftPane;        // 0x28
    nn::ui2d::Pane* mTopRightPane;       // 0x30
    nn::ui2d::Pane* mBottomLeftPane;     // 0x38
    nn::ui2d::Pane* mBottomRightPane;    // 0x40
    BoxCursorNode* mActiveNode;          // 0x48
    BoxCursorNode* mReservedActiveNode;  // 0x50
    sead::Vector2f mActiveNodePosition;  // 0x58
};
KSYS_CHECK_SIZE_NX150(BoxCursorControl, 0x60);

}  // namespace eui
