#pragma once

#include "nn/ui2d/ui2d_Pane.h"

namespace eui {

/// A pane that can be hit-tested against a bounding box.
class BoundingEx : public nn::ui2d::Pane {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Pane)
};

}  // namespace eui
