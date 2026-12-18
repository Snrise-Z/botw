#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiAddOnContentShop.h"
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class AnimButton;
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

class PaPauseSavePart;

/// One variant of a button guide: the icon frame to show and the message id to display.
struct ButtonGuide {
    s32 frame;
    sead::SafeString message;
};

/// A set of button guide variants and the number of variants that are actually available.
struct GuideTable {
    s32 count;
    const ButtonGuide* guides;
};

/// The part of the pause menu's save screen that owns the six sub-menu tabs (options, system,
/// controller, DLC, eShop and "to title") and the control guide shown in "Pa_AllTips_00".
class PaPauseSavePart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit PaPauseSavePart(eui::LayoutEx* owner);
    ~PaPauseSavePart() override;

    /// Caches the system tab buttons and creates the animators that hang off them.
    void cacheSystemTabButtons();

    /// Opens or closes the part's state machine. @return whether the request was accepted.
    bool setActive(bool active);
    /// @return whether the part is doing something and should not be left alone.
    bool isBusy();

    virtual void init() override;
    virtual void update() override;

    void onScreenOpenStart() override;
    void onScreenButtonOnStart(eui::AnimButton* button) override;
    void onScreenButtonOffStart() override;

private:
    /// The pause menu's system tab buttons, in tag order (tags 0x4d to 0x52).
    eui::AnimButton* mSystemTabButtons[6] = {};  // 0x130

    /// The "Pa_AllTips_00" layout that holds the control guide.
    eui::LayoutEx* mLayoutAllTips = nullptr;  // 0x160

    eui::Animator* mTypeAnim = nullptr;             // 0x168
    eui::Animator* mOpenLAnim = nullptr;            // 0x170
    eui::Animator* mOpenZRAnim = nullptr;           // 0x178
    eui::Animator* mOpenRAnim = nullptr;            // 0x180
    eui::Animator* mOpenYAnim = nullptr;            // 0x188
    eui::Animator* mOpenPlusMinusAnim = nullptr;    // 0x190
    eui::Animator* mOpenCrossKeyAnim = nullptr;     // 0x198
    eui::Animator* mOpenRStickPressAnim = nullptr;  // 0x1a0
    eui::Animator* mOptionAnim = nullptr;           // 0x1a8
    eui::Animator* mNewAnim = nullptr;              // 0x1b0
    eui::Animator* mDlcBtnAnim = nullptr;           // 0x1b8

    /// The system tab that is currently selected.
    s32 mSelectedTab = 0;  // 0x1c0

    AddOnContentShop mAddOnContentShop;  // 0x1c8

    /// Set once the load-save-slot demo event has been played.
    bool mEventTriggered = false;  // 0x268
};
KSYS_CHECK_SIZE_NX150(PaPauseSavePart, 0x270);

/// The state the part is put into when it is activated.
extern ksys::frm::State<PaPauseSavePart> sStateWait;

/// Enables or disables the system tab buttons according to the current game state.
void updateSystemTabButtonsEnabled(PaPauseSavePart* part);

}  // namespace uking::ui
