#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;
class InstParamPack;

/// A singly-linked list of base proc handles belonging to a drop entry.
class DropHandleList {
public:
    DropHandleList();
    ~DropHandleList();

    struct Node {
        Node();

        /// Requests the creation of the actor for this node and stores its approach type.
        void createProc(const sead::SafeString& name, InstParamPack& params, s32 approach_type);

        /* 0x00 */ Node* next;
        /* 0x08 */ BaseProcHandle handle;
        /* 0x18 */ s32 approach_type;
    };
    KSYS_CHECK_SIZE_NX150(Node, 0x20);

    /// Adds the node to the front of the list.
    void pushFront(Node* node);

    bool isEmpty() const { return mHead == nullptr; }

    /// Deletes every proc in the list and returns the nodes to the drop manager.
    void deleteProcs(Actor* actor, bool set_matrix);

    /// Returns whether every proc in the list has finished being created (successfully or not).
    bool hasNoPendingProcs() const;

private:
    /* 0x00 */ Node* mHead = nullptr;
};
KSYS_CHECK_SIZE_NX150(DropHandleList, 0x8);

}  // namespace ksys::act
