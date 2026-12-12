#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::reaction {

/// Table of per-slot pools used when emitting reaction effects.
class ReactionEmitSlotTable {
public:
    ReactionEmitSlotTable();
    virtual ~ReactionEmitSlotTable();

private:
    static constexpr s32 NumSlots = 13;

    struct Node {
        /* 0x00 */ Node* mFreeList;
        /* 0x08 */ u32 _8;
        /* 0x0c */ u32 _c;
        /* 0x10 */ f32 _10;
        /* 0x18 */ sead::ListNode mListNode;
    };

    class Slot : public sead::ListImpl {
    public:
        bool clear() {
            if (!mBuffer)
                return false;

            sead::ListNode* node = mStartEnd.next();
            while (node != &mStartEnd) {
                sead::ListNode* next = node->next();
                erase(node);

                auto* n = reinterpret_cast<Node*>(reinterpret_cast<u8*>(node) -
                                                  offsetof(Node, mListNode));
                n->mFreeList = mFreeList;
                mFreeList = n;
                node = next;
            }

            delete[] static_cast<u8*>(mBuffer);
            mFreeList = nullptr;
            mBuffer = nullptr;
            return true;
        }

        friend class ReactionEmitSlotTable;

    private:
        /* 0x18 */ Node* mFreeList = nullptr;
        /* 0x20 */ void* mBuffer = nullptr;
        /* 0x28 */ s32 mCapacity = 0;
    };

    /* 0x008 */ Slot mSlots[NumSlots];
    /* 0x278 */ u32 _278 = 0;
    /* 0x280 */ sead::CriticalSection mCriticalSection;
};

}  // namespace ksys::reaction
