/**
 * @file PaneBase.h
 * @brief Base class of a UI panel.
 */

#pragma once

// Local override of the nnware PaneBase header (see ui2d_Pane.h for why this override exists).
// nn::ui2d::detail::PaneBase lives in its own header here so that every class has a header named
// after it.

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
