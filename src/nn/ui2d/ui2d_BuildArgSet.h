#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

class Layout;
class TextSearcher;

/// The set of arguments and resources used to build a pane.
struct BuildArgSet {
    u8 _00[0x18];
    TextSearcher* mTextSearcher;  // 0x18
    Layout* mLayout;              // 0x20
};

}  // namespace nn::ui2d
