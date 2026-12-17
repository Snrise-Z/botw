#pragma once

#include <container/seadListImpl.h>
#include "Game/Actor/System/actTgtHitFilterCallback.h"

namespace uking::act {

/// An entry in a target sensor's hit filter list.
class TgtHitFilter : public sead::ListNode {
public:
    /* 0x10 */ TgtHitFilterCallback* mCallback = nullptr;
    /// The list this filter is currently attached to, or null if it is not attached.
    /* 0x18 */ sead::ListImpl* mList = nullptr;
};

}  // namespace uking::act
