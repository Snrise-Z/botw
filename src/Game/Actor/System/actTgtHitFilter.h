#pragma once

#include <container/seadListImpl.h>
#include "Game/Actor/System/actTgtHitFilterCallback.h"

namespace uking::act {

/// An entry in a target sensor's hit filter list.
class TgtHitFilter : public sead::ListNode {
public:
    /* 0x10 */ TgtHitFilterCallback* mCallback = nullptr;
    /* 0x18 */ void* _18 = nullptr;
};

}  // namespace uking::act
