#include "KingSystem/System/UI/euiButtonGroup.h"

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace eui {

namespace {

/// Compares a button name against the name stored in a layout, up to the fixed
/// maximum length of a pane name.
bool isNameEqual(const char* name, const char* button_name) {
    for (s32 i = 0; i < 64; ++i) {
        if (name[i] != button_name[i])
            return false;
        if (name[i] == '\0')
            return true;
    }
    return true;
}

}  // namespace

ButtonGroup::ButtonGroup()
    : mButtons(), mActiveButtons(), mCurrentButton(nullptr), mDragButton(nullptr), mFlags(3) {}

ButtonGroup::~ButtonGroup() {}

void ButtonGroup::SetTouchDevice(bool enabled) {
    mFlags = enabled ? (mFlags | Flag_TouchDevice) : (mFlags & ~Flag_TouchDevice);

    for (auto it = mButtons.begin(); it != mButtons.end(); ++it)
        static_cast<AnimButton&>(*it).SetTouch(enabled);
}

bool ButtonGroup::IsExistExcludingDown() const {
    if ((mFlags & Flag_Enabled) == 0)
        return false;
    auto& buttons = const_cast<ButtonGroup*>(this)->mButtons;
    for (auto it = buttons.begin(); it != buttons.end(); ++it) {
        const auto& button = static_cast<const ButtonBase&>(*it);
        if ((button.mFlags & ButtonBase::Flag_DecisionButton) != 0 && button.IsDowning())
            return true;
    }
    return false;
}

AnimButton* ButtonGroup::FindDownButton() {
    for (auto it = mButtons.begin(); it != mButtons.end(); ++it) {
        auto& button = static_cast<AnimButton&>(*it);
        if (button.IsDowning())
            return &button;
    }
    return nullptr;
}

AnimButton* ButtonGroup::FindButtonByName(const char* name) {
    for (auto it = mButtons.begin(); it != mButtons.end(); ++it) {
        auto& button = static_cast<AnimButton&>(*it);
        if (isNameEqual(name, button.mName))
            return &button;
    }
    return nullptr;
}

// NON_MATCHING: only register allocation and instruction scheduling differ.
AnimButton* ButtonGroup::FindButtonByNameWithParentParts(const char* name,
                                                         const char* parent_parts_name) {
    for (auto it = mButtons.begin(); it != mButtons.end(); ++it) {
        auto& button = static_cast<AnimButton&>(*it);
        const u16 flags = button.mFlags;
        LayoutEx* parent = button.getLayout();
        if ((flags & ButtonBase::Flag_AnimButton) != 0)
            parent = parent->mParentLayout;

        if (!isNameEqual(name, button.mName))
            continue;
        if (parent == nullptr)
            continue;
        if (isNameEqual(parent_parts_name, parent->GetPane()->GetName()))
            return &button;
    }
    return nullptr;
}

// NON_MATCHING: the compiler hoists the layout load above the animation flag load.
AnimButton* ButtonGroup::FindButtonByNameWithParentLayout(const char* name,
                                                          const LayoutEx* layout) {
    for (auto it = mButtons.begin(); it != mButtons.end(); ++it) {
        auto& button = static_cast<AnimButton&>(*it);
        const u16 flags = button.mFlags;
        LayoutEx* parent = button.getLayout();
        if ((flags & ButtonBase::Flag_AnimButton) != 0)
            parent = parent->mParentLayout;

        if (isNameEqual(name, button.mName) && parent == layout)
            return &button;
    }
    return nullptr;
}

AnimButton* ButtonGroup::FindButtonByTag(s32 tag) {
    for (auto it = mButtons.begin(); it != mButtons.end(); ++it) {
        auto& button = static_cast<AnimButton&>(*it);
        if (button.mTag == tag)
            return &button;
    }
    return nullptr;
}

void ButtonGroup::ForceOffAll() {
    for (auto it = mButtons.begin(); it != mButtons.end(); ++it)
        static_cast<AnimButton&>(*it).ForceOff();
}

// NON_MATCHING: the compiler lays the branch blocks out differently and calls IsExistExcludingDown
// instead of inlining it.
void ButtonGroup::Update(const sead::Vector2f* pos, bool is_on, bool is_release, bool is_touch) {
    s32 mode = 0;
    AnimButton* candidate = nullptr;
    bool keep_drag = false;

    if (mDragButton != nullptr) {
        AnimButton* drag_button = mDragButton;
        drag_button->UpdateDrag(pos);

        if (pos != nullptr && (mFlags & Flag_InputEnabled) != 0 &&
            (drag_button->mFlags & ButtonBase::Flag_Active) != 0) {
            candidate = drag_button;
            if (IsExistExcludingDown()) {
                candidate = nullptr;
                mode = 1;
            } else {
                mode = 2;
                keep_drag = !is_release;
            }
        }

        if (!keep_drag) {
            drag_button->FinishDrag(pos);
            if ((drag_button->mFlags & ButtonBase::Flag_OnOffState) != 0)
                mCurrentButton = nullptr;
            mDragButton = nullptr;
        }
    }

    if (!keep_drag) {
        AnimButton* previous = mCurrentButton;

        if (pos != nullptr && (mFlags & Flag_InputEnabled) != 0) {
            for (auto it = mButtons.rbegin(); it != mButtons.rend(); ++it) {
                auto* button = static_cast<AnimButton*>(&*it);
                if ((button->mFlags & ButtonBase::Flag_Active) == 0 || !button->HitTest(*pos))
                    continue;

                if (mode == 1) {
                    // A decision button is already downing, so keep the current button.
                } else if (mode != 0) {
                    candidate = button;
                } else if (IsExistExcludingDown()) {
                    mode = 1;
                } else {
                    mode = 2;
                    candidate = button;
                }
                break;
            }
        }

        if ((mFlags & Flag_TouchDevice) == 0) {
            if (previous != candidate) {
                if (previous != nullptr)
                    previous->Off();
                if (candidate != nullptr) {
                    candidate->getLayout()->mScreen->setButtonStateChanged();
                    candidate->On();
                }
                mCurrentButton = candidate;
            }

            if (candidate != nullptr &&
                (is_on || (is_touch && (candidate->mFlags & ButtonBase::Flag_RepeatOn) != 0))) {
                if (mode == 1) {
                    // Keep the current state.
                } else if (mode != 0 || !IsExistExcludingDown()) {
                    mode = 2;
                    candidate = mCurrentButton;
                    candidate->Down();
                    if (is_touch)
                        candidate->mFlags |= ButtonBase::Flag_Decided;
                    else
                        candidate->mFlags &= ~ButtonBase::Flag_Decided;
                } else {
                    mode = 1;
                }
            }
        } else {
            if (previous == candidate) {
                if (candidate != nullptr && is_touch &&
                    (candidate->mFlags & ButtonBase::Flag_RepeatOn) != 0) {
                    if (mode == 1) {
                        // Keep the current state.
                    } else if (mode != 0 || !IsExistExcludingDown()) {
                        mode = 2;
                        candidate->Down();
                        mCurrentButton->mFlags |= ButtonBase::Flag_Decided;
                        if ((mCurrentButton->mFlags & ButtonBase::Flag_DownWithTouchOn) == 0)
                            candidate->On();
                    } else {
                        mode = 1;
                    }
                }
            } else {
                if (previous != nullptr &&
                    (previous->mFlags & ButtonBase::Flag_DownWithTouchOn) == 0) {
                    if (!is_release) {
                        previous->Off();
                    } else if (mode == 1) {
                        previous->Off();
                    } else if (mode != 0) {
                        previous->Down();
                    } else if (IsExistExcludingDown()) {
                        mode = 1;
                        previous->Off();
                    } else {
                        mode = 2;
                        previous->Down();
                    }
                }

                if (candidate != nullptr) {
                    if (is_on || (candidate->mFlags & ButtonBase::Flag_NoTrigTouchOn) != 0) {
                        if (mode == 1) {
                            // Keep the current state.
                        } else if (mode == 0) {
                            if (IsExistExcludingDown())
                                mode = 1;
                            else
                                mode = 2;
                        }
                        candidate->getLayout()->mScreen->setButtonStateChanged();
                        if ((candidate->mFlags & ButtonBase::Flag_DownWithTouchOn) != 0)
                            candidate->Down();
                        else
                            candidate->On();
                    } else {
                        candidate = nullptr;
                    }
                }
                mCurrentButton = candidate;
            }
        }

        if (mCurrentButton != nullptr) {
            AnimButton* button = mCurrentButton;
            if ((button->mFlags & ButtonBase::Flag_DragButton) != 0) {
                bool start_drag;
                if ((button->mFlags & ButtonBase::Flag_OnOffState) != 0) {
                    start_drag = true;
                } else if (!is_on) {
                    start_drag = false;
                } else if (mode == 1) {
                    start_drag = false;
                } else if (mode != 0) {
                    start_drag = true;
                } else if ((mFlags & Flag_Enabled) == 0) {
                    start_drag = true;
                } else {
                    start_drag = !IsExistExcludingDown();
                }

                if (start_drag && mDragButton == nullptr && !is_release) {
                    mDragButton = mCurrentButton;
                    mDragButton->StartDrag(*pos);
                }
            }
        }
    }

    for (auto it = mActiveButtons.begin(); it != mActiveButtons.end();) {
        ButtonBase& button = *it;
        auto next = it;
        ++next;
        button.Update(1.0f);
        if (button.mState == ButtonBase::State::Off && button.mStateQueueSize == 0)
            mActiveButtons.erase(it);
        it = next;
    }
}

}  // namespace eui
