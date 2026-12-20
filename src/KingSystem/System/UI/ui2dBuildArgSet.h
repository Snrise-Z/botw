#pragma once

#include <basis/seadTypes.h>
#include <nn/ui2d/ui2d_Layout.h>

// Declaration for the (not yet decompiled) nn::ui2d build argument type used by the UI code.
// The members the decompiled layout building code reads are modelled; the regions between them are
// not named yet.

namespace nn::ui2d {

class Pane;
class TextSearcher;
struct ResExtUserDataList;

struct BuildArgSet {
    u8 _0[0x18];                                 // 0x00
    TextSearcher* mTextSearcher;                 // 0x18
    Layout* mLayout;                             // 0x20
    u8 _28[0x8];                                 // 0x28
    BuildResSet* mBuildResSet;                   // 0x30
    BuildResSet* mPartsBuildResSet;              // 0x38
    u8 mFlags;                                   // 0x40
    u8 _41[0xf];                                 // 0x41
    Pane* mParentPane;                           // 0x50
    u64 _58;                                     // 0x58
    const ResExtUserDataList* mExtUserDataList;  // 0x60
    /// Whether the layout being built is a parts layout.
    bool mIsParts;  // 0x68
    /// Whether the text of the layout is stored as UTF-8.
    bool mIsUtf8;  // 0x69
};

}  // namespace nn::ui2d
