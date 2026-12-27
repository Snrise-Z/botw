#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiButtonBase.h"
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {

class LayoutEx;

/// A group of animated buttons that belong to one screen. The group performs the hit testing
/// and drives the buttons' state machines from the input that the screen passes to Update.
class ButtonGroup {
public:
    enum Flag : u32 {
        Flag_Enabled = 1 << 0,
        Flag_InputEnabled = 1 << 1,
        Flag_TouchDevice = 1 << 2,
    };

    ButtonGroup();
    virtual ~ButtonGroup();

    /// Updates every button of the group.
    /// @param pos        position of the touch or cursor, or null when there is no input.
    /// @param is_on      whether the "on" input is being pressed.
    /// @param is_release whether the input was released this frame.
    /// @param is_touch   whether the input comes from the touch screen.
    virtual void Update(const sead::Vector2f* pos, bool is_on, bool is_release, bool is_touch);

    /// Enables or disables touch input for every button of the group.
    void SetTouchDevice(bool enabled);

    /// @return the first button that is currently being held down, if any.
    AnimButton* FindDownButton();
    AnimButton* FindButtonByName(const char* name);
    AnimButton* FindButtonByNameWithParentParts(const char* name, const char* parent_parts_name);
    AnimButton* FindButtonByNameWithParentLayout(const char* name, const LayoutEx* layout);
    AnimButton* FindButtonByTag(s32 tag);
    AnimButton* FindButtonByLayout(const LayoutEx* layout) {
        for (auto& button : mButtons) {
            if (button.getLayout() == layout)
                return static_cast<AnimButton*>(&button);
        }
        return nullptr;
    }

    /// @return whether a button (other than one being held down) is downing.
    bool IsExistExcludingDown() const;

    /// Forces every button of the group off.
    void ForceOffAll();

    /// Marks every button of the group as a decision button.
    void SetDecisionButtons() {
        for (auto it = mButtons.begin(); it != mButtons.end(); ++it)
            static_cast<ButtonBase&>(*it).mFlags |= ButtonBase::Flag_DecisionButton;
    }

    /// Marks every button of the group as a decision button and deactivates it.
    void SetDecisionButtonsAndDeactivate() {
        for (auto it = mButtons.begin(); it != mButtons.end(); ++it) {
            auto& button = static_cast<ButtonBase&>(*it);
            button.mFlags |= ButtonBase::Flag_DecisionButton;
            button.SetActive(false);
        }
    }

    /// Links a button into the group. The button is linked through ControlBase::m_Link.
    void AddButton(ControlBase& button) { mButtons.push_back(button); }

    /// Marks the button as active by putting it at the head of the active button list. The
    /// button is linked through ButtonBase::mLink and stays in the list until its state machine
    /// returned to Off with no pending request.
    void AddActiveButton(ButtonBase& button) {
        mActiveButtons.insert(mActiveButtons.begin(), button);
    }

protected:
    friend class ControlCreator;

    typedef nn::util::IntrusiveList<
        ControlBase,
        nn::util::IntrusiveListMemberNodeTraits<ControlBase, &ControlBase::m_Link, ControlBase>>
        ControlList;
    typedef nn::util::IntrusiveList<ButtonBase, nn::util::IntrusiveListMemberNodeTraits<
                                                    ButtonBase, &ButtonBase::mLink, ButtonBase>>
        ButtonList;

    ControlList mButtons;        // 0x08
    ButtonList mActiveButtons;   // 0x18
    AnimButton* mCurrentButton;  // 0x28
    AnimButton* mDragButton;     // 0x30

public:
    u32 mFlags;  // 0x38
};
KSYS_CHECK_SIZE_NX150(ButtonGroup, 0x40);

}  // namespace eui
