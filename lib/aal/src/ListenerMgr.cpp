#include "aal/ListenerMgr.h"

#include <cstddef>
#include <new>

#include <heap/seadHeap.h>

#include "aal/Listener.h"
#include "aal/ListenerPoser.h"

namespace aal {

ListenerMgr::ListenerMgr() : mInitialized(false), mMaxNum(0) {}

// NON_MATCHING: the destructor inlines finalize() and the compiler zeroes the
// free-list base register through the register already holding &mFreeList instead
// of mMaxNum's own base register. The instructions are otherwise identical.
ListenerMgr::~ListenerMgr() {
    finalize();
}

void ListenerMgr::initialize(int maxNum, sead::Heap* heap) {
    if (mInitialized)
        return;

    if (maxNum > 0) {
        const s32 size = maxNum * static_cast<s32>(sizeof(Listener));
        u8* buffer = new (heap, 8, std::nothrow) u8[size];
        if (buffer != nullptr) {
            mFreeList.setWork(buffer, sizeof(Listener), maxNum);
            mMaxNum = maxNum;
        }
    }

    mListenerPoserList.initOffset(offsetof(ListenerPoser, mListNode));
    mInitialized = true;
}

// NON_MATCHING: the compiler zeroes the free-list base register through the
// register already holding &mFreeList instead of mMaxNum's own base register.
// The instructions are otherwise identical.
void ListenerMgr::finalize() {
    if (!mInitialized)
        return;

    if (mFreeList.work() != nullptr) {
        sead::ListNode* const end = mListenerList.endNode();
        sead::ListNode* node = mListenerList.firstNode();
        while (node != end) {
            sead::ListNode* const next = node->next();
            mListenerList.erase(node);
            Listener* listener = ListenerList::getListenerFromNode(node);
            listener->~Listener();
            mFreeList.free(listener);
            node = next;
        }

        if (mFreeList.work() != nullptr)
            delete[] static_cast<u8*>(mFreeList.work());
        mMaxNum = 0;
        mFreeList.reset();
    }

    mListenerPoserList.clear();
    mInitialized = false;
}

// NON_MATCHING: the compiler folds the listener pointer into the offsets of its
// members and compares list nodes instead of listener objects, so registers are
// allocated differently. The control flow and results are identical.
Listener* ListenerMgr::createListener(const sead::SafeStringBase<char>& name) {
    if (mFreeList.work() == nullptr)
        return nullptr;

    if (!mListenerList.isEmpty()) {
        Listener* const end = ListenerList::getListenerFromNode(mListenerList.endNode());
        sead::ListNode* node = mListenerList.firstNode();
        for (Listener* listener = ListenerList::getListenerFromNode(node); listener != end;) {
            // A listener with this name already exists; don't create a duplicate.
            if (listener->getObjName() == name)
                return nullptr;
            node = node->next();
            listener = ListenerList::getListenerFromNode(node);
        }
    }

    if (name.isEmpty())
        return nullptr;

    if (mListenerList.size() >= mMaxNum)
        return nullptr;

    Listener* listener = static_cast<Listener*>(mFreeList.alloc());
    new (listener) Listener();
    mListenerList.pushBack(listener);
    if (listener == nullptr)
        return nullptr;
    listener->setObjName(name);
    return listener;
}

void ListenerMgr::destroyListener(Listener* listener) {
    if (mFreeList.work() == nullptr)
        return;

    if (mListenerList.indexOf(listener) < 0)
        return;

    mListenerList.erase(&listener->mListNode);
    listener->~Listener();
    mFreeList.free(listener);
}

Listener* ListenerMgr::getListener(int index) {
    if (mFreeList.work() == nullptr)
        return nullptr;
    if (index >= mListenerList.size())
        return nullptr;
    return mListenerList.nth(index);
}

const Listener* ListenerMgr::getListener(int index) const {
    if (mFreeList.work() == nullptr)
        return nullptr;
    if (index >= mListenerList.size())
        return nullptr;
    return mListenerList.nth(index);
}

// NON_MATCHING: only the registers holding the list offset and the iterator
// object are swapped; every instruction is otherwise identical.
ListenerPoser* ListenerMgr::findListenerPoser(const sead::SafeStringBase<char>& name) {
    if (mListenerPoserList.isEmpty())
        return nullptr;

    const auto end = mListenerPoserList.end();
    for (auto it = mListenerPoserList.begin(); it != end; ++it) {
        if (it->getObjName() == name)
            return &*it;
    }
    return nullptr;
}

void ListenerMgr::addListenerPoser(ListenerPoser* poser) {
    mListenerPoserList.pushBack(poser);
}

void ListenerMgr::removeListenerPoser(ListenerPoser* poser) {
    if (mListenerPoserList.indexOf(poser) < 0)
        return;
    mListenerPoserList.erase(poser);
}

}  // namespace aal
