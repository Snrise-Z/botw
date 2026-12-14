#pragma once

#include <basis/seadTypes.h>
#include <container/seadFreeList.h>
#include <container/seadListImpl.h>
#include <hostio/seadHostIONode.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/SoundSourceUnifierSource.h"
#include "aal/SoundSourceUnifierTarget.h"

namespace sead {
class Heap;
}

namespace aal {

class SoundSource;

/// Groups sound sources that share the same asset and group so that they are played through a
/// single speaker balance unifier.
class SoundSourceUnifier : public sead::hostio::Node {
public:
    struct InitializeArg {
        /* 0x00 */ s32 mSourceNum;
        /* 0x04 */ s32 mTargetNum;
    };

    SoundSourceUnifier();
    virtual ~SoundSourceUnifier();

    void initialize(const InitializeArg& arg, sead::Heap* heap);
    void finalize();
    void calc();
    SoundSourceUnifierSource* allocSource(SoundSource* soundSource);
    void freeSource(SoundSourceUnifierSource* source, f32 fadeOut);

private:
    // ListImpl's node-based mutators are protected, so expose the few operations we need.
    class List : public sead::ListImpl {
    public:
        void pushBack(sead::ListNode* node) { ListImpl::pushBack(node); }
        void eraseNode(sead::ListNode* node) { ListImpl::erase(node); }
        sead::ListNode* startNode() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }
    };

    static SoundSourceUnifierSource* toSource(sead::ListNode* node);
    static SoundSourceUnifierTarget* toTarget(sead::ListNode* node);

    /* 0x08 */ bool mInitialized = false;
    /* 0x10 */ List mSourceList;
    /* 0x28 */ sead::FreeList mSourceFreeList;
    /* 0x38 */ s32 mSourceNum = 0;
    /* 0x40 */ List mTargetList;
    /* 0x58 */ sead::FreeList mTargetFreeList;
    /* 0x68 */ s32 mTargetNum = 0;
    /* 0x70 */ sead::CriticalSection mCriticalSection;
    /* 0xb0 */ bool mPaused = false;
    /* 0xb4 */ f32 mFadeInTime = 560.0f;
    /* 0xb8 */ f32 mFadeOutTime = 450.0f;
};
KSYS_CHECK_SIZE_NX150(SoundSourceUnifier, 0xc0);

}  // namespace aal
