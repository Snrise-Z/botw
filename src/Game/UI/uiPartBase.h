#pragma once

#include "KingSystem/System/UI/uiControl.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::ui {
class ScreenBaseEx;
}

namespace uking::ui {

/// Base class of the individual parts that make up a UI screen.
class PartBase : public ksys::ui::Control {
public:
    PartBase();
    virtual ~PartBase();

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

protected:
    ksys::ui::ScreenBaseEx* mOwnerScreen = nullptr;  // 0x128
};
KSYS_CHECK_SIZE_NX150(PartBase, 0x130);

}  // namespace uking::ui
