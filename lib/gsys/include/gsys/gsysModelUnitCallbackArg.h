#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace gsys {

class ModelDrawObj;
class ModelUnit;

/// The argument that is passed to a ModelUnitCallback.
///
/// A callback is either run while a unit is queued into the views (see calcQueue_) or while the
/// draw objects of a unit's draw array are set up (see calcDrawArray_); mType selects the two
/// cases. mViewIndex is -1 when the callback applies to the unit as a whole.
class ModelUnitCallbackArg {
public:
    u32 mType;               // 0x00
    ModelUnit* mUnit;        // 0x08
    ModelDrawObj* mDrawObj;  // 0x10
    void* mUserData;         // 0x18
    s32 mViewIndex;          // 0x20
    u8 _24[0x80 - 0x24];     // 0x24
    /// Non-zero while the clustered renderer is drawing the model unit.
    bool mIsVisible;  // 0x80
};
KSYS_CHECK_SIZE_NX150(ModelUnitCallbackArg, 0x88);

}  // namespace gsys
