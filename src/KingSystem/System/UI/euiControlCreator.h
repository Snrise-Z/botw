#pragma once

#include <nn/gfx/gfx_Device.h>
#include <nn/ui2d/ui2d_ControlCreator.h>
#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/System/UI/euiControlBase.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Layout;
}

namespace eui {

class AnimButton;
class ButtonGroup;

/// Builds the controls of a screen's layout. Buttons are added to the screen's button group, the
/// other controls are inserted into the screen's control lists.
class ControlCreator : public nn::ui2d::ControlCreator {
public:
    typedef nn::util::IntrusiveList<
        ControlBase,
        nn::util::IntrusiveListMemberNodeTraits<ControlBase, &ControlBase::m_Link, ControlBase>>
        ControlList;

    ControlCreator(ButtonGroup* button_group, ControlList* control_list,
                   ControlList* anim_control_list);
    ~ControlCreator() override;

    ControlBase* CreateControl(nn::gfx::Device* device, nn::ui2d::Layout* layout,
                               const nn::ui2d::ControlSrc& src) override;
    ControlBase* CreateControlImpl_(const nn::ui2d::ControlSrc& src,
                                    nn::ui2d::Layout* layout) override;
    virtual void InsertButtonToButtonGroup_(AnimButton* button);

private:
    ButtonGroup* mButtonGroup;      // 0x08
    ControlList* mControlList;      // 0x10
    ControlList* mAnimControlList;  // 0x18
};
KSYS_CHECK_SIZE_NX150(ControlCreator, 0x20);

}  // namespace eui
