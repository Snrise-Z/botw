#pragma once

#include <cstddef>

#include <container/seadFreeList.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include <prim/seadPtrUtil.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The debug board that shows the "NOW LOADING" text. While the game is loading it moves the
/// player and the look-at camera to the tracked positions stored in its entry list.
class NowLoadingDebugBoard {
    SEAD_RTTI_BASE(NowLoadingDebugBoard)

public:
    NowLoadingDebugBoard();
    virtual ~NowLoadingDebugBoard() = default;

    /// One tracked position of the board. Entries are kept in an intrusive list and recycled
    /// through a free list that threads the unused entries by their first word.
    class Entry {
        SEAD_RTTI_BASE(Entry)

    public:
        virtual void reset();
        virtual void destroy();

        sead::Vector3f mPos;       // 0x08
        sead::ListNode mListNode;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x28);

    /// Update argument that receives the step the board has reached.
    class CalcArg {
        SEAD_RTTI_BASE(CalcArg)

    public:
        virtual ~CalcArg() = default;

        s32 mStep = 0;  // 0x08
    };

    /// Unused update argument; it is only kept for the callback's signature.
    class CalcParam {
        SEAD_RTTI_BASE(CalcParam)

    public:
        virtual ~CalcParam() = default;
    };

    void calc(CalcArg* arg, CalcParam* param);

private:
    /// The board's tracked-position list. The entries' list nodes are stored at a fixed offset,
    /// so the list needs the entry type to recover the entry from a node.
    class EntryList : public sead::ListImpl {
    public:
        sead::ListNode* frontNode() const { return sead::ListImpl::front(); }

        Entry* front() const {
            sead::ListNode* node = frontNode();
            if (!node)
                return nullptr;

            return reinterpret_cast<Entry*>(
                sead::PtrUtil::addOffset(node, -offsetof(Entry, mListNode)));
        }

        void pushBack(Entry* entry) { sead::ListImpl::pushBack(&entry->mListNode); }
        void erase(sead::ListNode* node) { sead::ListImpl::erase(node); }
    };
    KSYS_CHECK_SIZE_NX150(EntryList, 0x18);

    s32 mState = 0;               // 0x08
    EntryList mList;              // 0x10
    sead::FreeList mFreeList;     // 0x28
    s32 mCapacity = 0;            // 0x38
    u8 mPool[2 * sizeof(Entry)];  // 0x3c
    ksys::StringBoard mBoard1;    // 0x90
    ksys::StringBoard mBoard2;    // 0x98
    ksys::StringBoard mBoard3;    // 0xa0
};
KSYS_CHECK_SIZE_NX150(NowLoadingDebugBoard, 0xa8);

/// Draws the "NOW LOADING" text of the given board.
void drawNowLoadingDebugText(NowLoadingDebugBoard* board);

}  // namespace uking
