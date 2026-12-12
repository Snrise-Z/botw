#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>

namespace ksys::phys {

/// A pool of pre-allocated, singly linked nodes.
class SystemNodePool {
public:
    SystemNodePool() {
        mHead = &mNodes[0];
        mTail = &mNodes[0];
        for (int i = 0; i < 9; ++i)
            mNodes[i].next = &mNodes[i + 1];
        mNodes[9].next = nullptr;
        mList.setBuffer(10, mBuffer);
    }

private:
    struct Node {
        Node* next;
        void* data;
    };

    sead::PtrArrayImpl mList;  // 0x00
    void* mHead{};             // 0x10
    void* mTail{};             // 0x18
    Node mNodes[10];           // 0x20
    void* mBuffer[10];         // 0xc0
};

}  // namespace ksys::phys
