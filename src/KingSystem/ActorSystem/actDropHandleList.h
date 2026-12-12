#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// A singly-linked list of base proc handles belonging to a drop entry.
class DropHandleList {
public:
    DropHandleList();

private:
    /* 0x00 */ void* mHead = nullptr;
};
KSYS_CHECK_SIZE_NX150(DropHandleList, 0x8);

}  // namespace ksys::act
