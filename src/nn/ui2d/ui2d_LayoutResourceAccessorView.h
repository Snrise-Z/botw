#pragma once

#include <basis/seadTypes.h>

namespace nn::ui2d {

class ResourceAccessor;

/// nn::ui2d::Layout keeps the resource accessor it was built from private, but the decompiled
/// layout code reads it to look up parts layout archives. This view exposes that member.
struct LayoutResourceAccessorView {
    u8 _0[0x40];                          // 0x00
    ResourceAccessor* mResourceAccessor;  // 0x40
};

}  // namespace nn::ui2d
