#pragma once

#include <math/seadVector.h>
#include "KingSystem/System/UI/uiScreenBaseEx.h"

namespace sead {
class Heap;
template <typename T>
class SafeStringBase;
}  // namespace sead

namespace nn::ui2d {
class Pane;
class Parts;
}

namespace eui {
class AnimButton;
class ControlBase;
class LayoutEx;
class PartsEx;
}  // namespace eui

namespace uking::ui {

class TouchController;

/// Base class of the game's UI screens.
class ScreenEx : public ksys::ui::ScreenBaseEx {
    SEAD_RTTI_OVERRIDE(ScreenEx, ksys::ui::ScreenBaseEx)

public:
    ScreenEx();
    ~ScreenEx() override;

    /// @return the index in the screen's update list, or -1 for a control not in the list.
    s32 getControlIndex(const eui::ControlBase* control);
    /// @return the control that was built from the given parts layout, or null.
    eui::ControlBase* findControlByLayout(eui::LayoutEx* layout);

    // ScreenEx adds a large block of virtual functions on top of ScreenBaseEx. The names below
    // follow the ones that the decompiled screens override; the remaining ones are named after
    // what their implementation does. The whole block is only declared so that the vtable layout
    // -- and therefore the offsets of the secondary vtables that the compiler-generated
    // constructors reference -- matches the original.
    virtual void initEnter();
    virtual void initRun();
    virtual void initLeave();
    virtual bool initReceiveMessage(const ksys::Message& message);
    virtual void openForEventClip();
    virtual void updateEventClipFrame();
    virtual void updateEventClipPartsFrame();
    virtual void closeForEventClip();
    virtual void setAnimTransformByName();
    virtual void setAnimTransformFrame();
    virtual void clearAnimTransform();
    virtual void setLayoutVisible(bool visible);
    virtual void onScreensLoaded();
    virtual void onInitBeforeStageGen();
    virtual void onStageChange();
    virtual void onUnload();
    virtual void onReloadFromGameData();
    virtual void onStageLoad();
    virtual void onStageLoaded();
    virtual void finishClose();
    virtual void onStageUnload();
    virtual void onPlayerReset();
    virtual void initializeImpl(sead::Heap* heap);
    virtual void onUpdate();
    virtual void updateImpl();
    virtual void requestOpen();
    virtual void requestClose();
    virtual void onOpenStart();
    virtual void onOpenEnd();
    virtual void onCloseStart();
    virtual void onCloseEnd();
    virtual void onButtonOnStart(eui::AnimButton* button);
    virtual void onButtonOnEnd();
    virtual void onButtonOffStart();
    virtual void onButtonOffEnd();
    virtual void onButtonDownStart(eui::AnimButton* button);
    virtual void onButtonDownEnd(eui::AnimButton* button);
    virtual void onButtonCancelStart();
    virtual void onButtonCancelEnd();
    virtual void onOpenForEventClip();
    virtual void receiveMessage();
    virtual void createButtonCallback();
    virtual void initMessageTransceivers();
    virtual void initPaneTouchCheckers();
    virtual void updatePaneTouchCheckers();
    virtual void registerParamPanes();
    virtual void notifyScreensLoaded();
    virtual void notifyInitBeforeStageGen();
    virtual void notifyStageChange();
    virtual void notifyUnload();
    virtual void notifyReloadFromGameData();
    virtual void notifyStageLoad();
    virtual void notifyStageLoaded();
    virtual void notifyFinishClose();
    virtual void notifyStageUnload();
    virtual void notifyPlayerReset();
    virtual void onSystemPauseBegin();
    virtual void releaseResourcesForSystemPause();
    virtual void restoreResourcesAfterSystemPause();
    virtual void updateForCameraMode();
    virtual void onListItemEnterView();
    virtual void onListItemLeaveView();
    virtual void onSlideContentButtonOnStart();
    virtual void onSlideContentButtonOnEnd();
    virtual void onSlideContentButtonOffStart();
    virtual void onSlideContentButtonOffEnd();
    virtual void onSlideContentButtonDownStart();
    virtual void onSlideContentButtonDownEnd();
    virtual void onSlideContentButtonCancelStart();
    virtual void onSlideContentButtonCancelEnd();
    /// Message hooks; both return whether the screen handled the message.
    virtual bool handleDirectMessage();
    virtual bool handleBrokerMessage();
    virtual void getPaneTouchCheckerTable();
    virtual void notifyListItemEnterView();
    virtual void notifyListItemLeaveView();
    virtual void notifySlideContentButtonOnStart();
    virtual void notifySlideContentButtonOnEnd();
    virtual void notifySlideContentButtonOffStart();
    virtual void notifySlideContentButtonOffEnd();
    virtual void notifySlideContentButtonDownStart();
    virtual void notifySlideContentButtonDownEnd();
    virtual void notifySlideContentButtonCancelStart();
    virtual void notifySlideContentButtonCancelEnd();

    /// Looks up a parts pane or a general pane in the screen's layout. Only use the optional
    /// parent output when the lookup succeeds.
    nn::ui2d::Pane* findPartsPaneByPath(const sead::SafeStringBase<char>& path,
                                        nn::ui2d::Pane** out);
    nn::ui2d::Pane* findPaneByPath(const sead::SafeStringBase<char>& path, nn::ui2d::Parts** out);

    /// Looks up the button with the given parts path in the screen's button group.
    eui::AnimButton* findButtonByPartsPath(const sead::SafeStringBase<char>& path);
    eui::AnimButton* findButtonByLayout(eui::LayoutEx* layout);

    TouchController* getTouchController();
    /// Positions are borrowed from the controller's input history for the current update.
    const sead::Vector2f& getTouchPosIfTouching();
    const sead::Vector2f& getTouchPos();

    /// Sets up the screen's control groups from the given creator table.
    void setCreatorTable(const void* table);

    /// Creates a parts layout of the given type from @a parts and adds it to this screen.
    eui::LayoutEx* createPartsLayout(sead::Heap* heap, s32 type, eui::LayoutEx* layout,
                                     const sead::SafeStringBase<char>& name, eui::PartsEx* parts,
                                     bool clone_buttons, bool clone_trace_gauge);

private:
    eui::AnimButton* findNextButtonAfterPane(nn::ui2d::Pane* pane, nn::ui2d::Pane* start,
                                             bool* reached_start);

    // The fields have not been decompiled yet. The class ends with a 400-entry pointer buffer
    // (used by an array) that reaches 0x3610, which is where the derived screens' fields start.
    u8 _300[0x3610 - 0x300];
};
KSYS_CHECK_SIZE_NX150(ScreenEx, 0x3610);

}  // namespace uking::ui
