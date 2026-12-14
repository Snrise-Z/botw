#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Layout.h>

// Declaration for the (not yet decompiled) nn::ui2d build argument type used by the UI code.
// Only the text searcher and the layout that a pane is built with are modelled so far.

namespace nn::ui2d {

class TextSearcher;

struct BuildArgSet {
    u8 _0[0x18];                  // 0x00
    TextSearcher* mTextSearcher;  // 0x18
    Layout* mLayout;              // 0x20
    u8 _28[0x40];                 // 0x28
};

}  // namespace nn::ui2d
