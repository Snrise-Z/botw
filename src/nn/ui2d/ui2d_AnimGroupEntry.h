#pragma once

#include <basis/seadTypes.h>

// Declaration for the (not yet decompiled) nn::ui2d animation group entry type used by
// eui::Animator.

namespace nn::ui2d {

/// A group entry in an animation resource. The name is stored inline at the start of the entry.
struct AnimGroupEntry {
    char mName[0x24];
};

}  // namespace nn::ui2d
