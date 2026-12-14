#pragma once

#include <nn/ui2d/ui2d_Bounding.h>

namespace eui {

/// A pane that can be hit-tested against a bounding box.
class BoundingEx : public nn::ui2d::Bounding {
public:
    NN_RUNTIME_TYPEINFO(nn::ui2d::Bounding)
};

}  // namespace eui
