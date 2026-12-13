#include "KingSystem/ActorSystem/actDropHandleList.h"

#include "KingSystem/ActorSystem/actDropMgr.h"

namespace ksys::act {

DropHandleList::DropHandleList() = default;

DropHandleList::~DropHandleList() {
    Node* node = mHead;
    while (node) {
        Node* next = node->next;
        node->handle.deleteProc();
        DropMgr::instance()->freeNode(node);
        node->handle.deleteProc();
        node = next;
    }
    mHead = nullptr;
}

}  // namespace ksys::act
