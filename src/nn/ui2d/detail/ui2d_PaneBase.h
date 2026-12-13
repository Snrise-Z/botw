/**
 * @file PaneBase.h
 * @brief Base class of UI panes.
 */

#pragma once

#include <nn/util.h>
#include <nn/util/util_IntrusiveList.h>

namespace nn::ui2d::detail {

class PaneBase {
    NN_NO_COPY(PaneBase);

public:
    PaneBase();
    virtual ~PaneBase();

    util::IntrusiveListNode m_Link;
};

}  // namespace nn::ui2d::detail
