#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class BoneHandleBase {
public:
    BoneHandleBase();
    virtual ~BoneHandleBase() { ; }

    bool isBound() const { return mIsBound; }

protected:
    /* 0x08 */ bool mIsBound = false;
    // Set from the is_dynamic argument of Actor::boneHandleStuff when the handle is bound; dynamic
    // handles are inserted into the actor's handle list in key order instead of at the back.
    /* 0x09 */ bool mIsDynamic = false;
    /* 0x10 */ BoneHandleBase* mPrev = nullptr;
    /* 0x18 */ BoneHandleBase* mNext = nullptr;
};
KSYS_CHECK_SIZE_NX150(BoneHandleBase, 0x20);

}  // namespace ksys::act
