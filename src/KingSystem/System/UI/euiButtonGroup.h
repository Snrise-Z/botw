#pragma once

#include <nn/util/util_IntrusiveList.h>
#include "KingSystem/System/UI/euiControlBase.h"

namespace eui {

/// A group of interactive controls that can be updated together.
class ButtonGroup {
public:
    ButtonGroup();
    virtual ~ButtonGroup();

    /// The controls that belong to the group. Controls are linked through ControlBase::m_Link.
    nn::util::IntrusiveList<ControlBase, nn::util::IntrusiveListMemberNodeTraits<
                                             ControlBase, &ControlBase::m_Link, ControlBase>>
        mButtons;  // 0x08
};

}  // namespace eui
