#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class BoneHandleBase {
public:
    BoneHandleBase();
    virtual ~BoneHandleBase() { ; }

protected:
    /* 0x08 */ bool mIsBound = false;
    /* 0x09 */ bool _9 = false;
    /* 0x10 */ BoneHandleBase* mPrev = nullptr;
    /* 0x18 */ BoneHandleBase* mNext = nullptr;
};
KSYS_CHECK_SIZE_NX150(BoneHandleBase, 0x20);

}  // namespace ksys::act
