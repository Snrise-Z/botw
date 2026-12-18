#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/System/UI/uiControl.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {
class ScreenBaseEx;
}

namespace uking::ui {

class ScreenEx;

/// Base class of the individual UI parts that make up a screen.
class PartBase : public ksys::ui::Control {
public:
    NN_RUNTIME_TYPEINFO(ksys::ui::Control)

    explicit PartBase(eui::LayoutEx* owner);
    ~PartBase() override = default;

    /// Sets the owner screen from the layout and initialises the control.
    void initOwnerScreen(eui::LayoutEx* owner);

    /// Returns the part that the owner screen's control at the given group index and item index
    /// refers to, or null if it is not a PartBase.
    PartBase* getOwnerScreenPartByGroupIndex(s32 groupIndex, s32 index);

    virtual void onSystemPauseBegin() {}
    virtual void releaseResourcesForSystemPause() {}
    virtual void restoreResourcesAfterSystemPause() {}
    virtual void onUpdateForCameraMode() {}
    virtual void onListItemEnterView() {}
    virtual void onListItemLeaveView() {}
    virtual void onSlideContentButtonOnStart() {}
    virtual void onSlideContentButtonOnEnd() {}
    virtual void onSlideContentButtonOffStart() {}
    virtual void onSlideContentButtonOffEnd() {}
    virtual void onSlideContentButtonDownStart() {}
    virtual void onSlideContentButtonDownEnd() {}
    virtual void onSlideContentButtonCancelStart() {}
    virtual void onSlideContentButtonCancelEnd() {}
    virtual void onScreenOpenStart() {}
    virtual void onScreenButtonOnStart(eui::AnimButton* button) {}
    virtual void onScreenButtonOffStart() {}
    virtual void onScreenCloseStart() {}
    virtual void onScreenCloseEnd() {}

    virtual void init() {}
    virtual void update() {}

protected:
    /// The screen that owns this part's layout.
    ScreenEx* mOwnerScreen = nullptr;  // 0x128
};
KSYS_CHECK_SIZE_NX150(PartBase, 0x130);

}  // namespace uking::ui
