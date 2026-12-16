#pragma once

#include <nn/ui2d/ui2d_Bounding.h>

namespace eui {

/// A pane that can be hit-tested against a bounding box.
class BoundingEx : public nn::ui2d::Bounding {
public:
    BoundingEx(const nn::ui2d::ResBounding* res, const nn::ui2d::ResBounding* res2,
               const nn::ui2d::BuildArgSet& args);
    BoundingEx(const BoundingEx& other);

    NN_RUNTIME_TYPEINFO(nn::ui2d::Bounding)
};

}  // namespace eui
