#pragma once

#include <cstddef>

#include <basis/seadTypes.h>
#include <container/seadFreeList.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>

#include "aal/Listener.h"

namespace sead {
class Heap;
}

namespace aal {

class ListenerPoser;

class ListenerMgr : public sead::hostio::Node {
public:
    ListenerMgr();
    virtual ~ListenerMgr();

    void initialize(int maxNum, sead::Heap* heap);
    void finalize();

    Listener* createListener(const sead::SafeStringBase<char>& name);
    void destroyListener(Listener* listener);

    Listener* getListener(int index);
    const Listener* getListener(int index) const;

    s32 getListenerNumMax() const { return mMaxNum; }

    ListenerPoser* findListenerPoser(const sead::SafeStringBase<char>& name);
    void addListenerPoser(ListenerPoser* poser);
    void removeListenerPoser(ListenerPoser* poser);

private:
    friend class SoundSource;
    friend class SpatialCalculator;
    friend class SpeakerBalanceUnifier;

    /// Intrusive list of listeners. The list node is embedded in Listener, so
    /// nodes and objects are converted using a fixed offset.
    class ListenerList : public sead::ListImpl {
    public:
        static Listener* getListenerFromNode(sead::ListNode* node) {
            return reinterpret_cast<Listener*>(reinterpret_cast<u8*>(node) -
                                               offsetof(Listener, mListNode));
        }

        sead::ListNode* firstNode() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }

        Listener* nth(int n) const {
            sead::ListNode* node = sead::ListImpl::nth(n);
            return node ? getListenerFromNode(node) : nullptr;
        }

        s32 indexOf(const Listener* listener) const {
            return sead::ListImpl::indexOf(&listener->mListNode);
        }

        void pushBack(Listener* listener) {
            listener->mListNode = sead::ListNode();
            sead::ListImpl::pushBack(&listener->mListNode);
        }

        void erase(sead::ListNode* node) { sead::ListImpl::erase(node); }
    };

    bool mInitialized;                                   // 0x08
    ListenerList mListenerList;                          // 0x10
    sead::FreeList mFreeList;                            // 0x28
    s32 mMaxNum;                                         // 0x38
    sead::OffsetList<ListenerPoser> mListenerPoserList;  // 0x40
};

static_assert(sizeof(ListenerMgr) == 0x58, "aal::ListenerMgr size mismatch");

}  // namespace aal
