#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace uking {

/// Manages the slots in which carried items can be placed.
class CarriedItemSlots {
public:
    void getItemPutOffset(sead::Vector3f* out, s32 index);
    void getItemPutRotate(sead::Vector3f* out, s32 index);
};

}  // namespace uking
