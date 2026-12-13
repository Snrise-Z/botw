#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

/// A singly-linked list of base proc handles belonging to a drop entry.
class DropHandleList {
public:
    DropHandleList();
    ~DropHandleList();

    struct Node {
        /* 0x00 */ Node* next;
        /* 0x08 */ BaseProcHandle handle;
        /* 0x18 */ u8 _18[0x8];
    };
    KSYS_CHECK_SIZE_NX150(Node, 0x20);

private:
    /* 0x00 */ Node* mHead = nullptr;
};
KSYS_CHECK_SIZE_NX150(DropHandleList, 0x8);

}  // namespace ksys::act
