#include "KingSystem/Event/evtEventFlow.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Event/evtEventResource.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/ksys.h"

namespace ksys::evt {

// The event flow that is currently being initialized or updated.
EventFlow* sCurrentEventFlow;

// NON_MATCHING: the compiler merges the zeroing of the state counter into the adjacent state
// store, so it emits one wider store instead of a separate one.
EventFlow::EventFlow() : mState(0), mName(), mEntryPointName(), mEventInfo() {
    mNumProcs = 0;
    mProcs = nullptr;
    mLastPlayerPos = sead::Vector2f::zero;
    mLastPlayerDir = sead::Vector2f::zero;
    mCounter = 0;
    mIndex = -1;
    mResource = nullptr;
    mHeap = nullptr;
    mFlag = false;
    mRefCount = 0;
}

// NON_MATCHING: purely codegen differences: the compiler strength-reduces the proc-link loops
// differently (it keeps a bounds-check selection and hoists the element offset differently)
// and folds the reload of the state counter after the state change.
void EventFlow::init(bool arg) {
    sCurrentEventFlow = this;

    if (mState == 1) {
        if (mCounter == 0) {
            bool is_timeline = false;
            mEventInfo.tryGetBoolByKey(&is_timeline, "is_timeline");
            if (is_timeline)
                mResource->initTimeline(mName);
            else
                mResource->initFlowchart(mName, mEntryPointName);
        }

        if (mResource->processResourceLoad(arg & 1)) {
            if (mResource->mFlags & 0x1000) {
                delete mResource;
                mResource = nullptr;
                mState = 0;
                mCounter = 0;
                mIndex = -1;
                return;
            }

            mState = 2;
            mCounter = 0;
        }
    }

    if (mState == 2) {
        if (mCounter == 0)
            prepareProcLinks();
        if (createActors(arg & 1)) {
            mState = 3;
            mCounter = 0;
        }
    }

    if (mIndex >= 0) {
        if (mState == 0) {
            mIndex = -1;
        } else if (mState == 3) {
            mState = 5;
            mCounter = 0;
            mIndex = -1;
        } else if (mState == 2) {
            for (s32 i = 0; i < mNumProcs; ++i)
                mProcs[i].handle.deleteProc();

            mState = 5;
            mCounter = 0;
            mIndex = -1;
        } else {
            ++mIndex;
        }
    }

    if (mState == 5) {
        if (mCounter == 0) {
            for (s32 i = 0; i < mNumProcs; ++i) {
                auto* proc = mProcs[i].link.getProc(nullptr);
                if (sead::IsDerivedFrom<act::Actor>(proc))
                    proc->deleteLater(act::BaseProc::DeleteReason::Normal);
            }
        }

        bool is_unused = true;
        for (s32 i = 0; i < mNumProcs; ++i) {
            if (mProcs[i].link.hasProc())
                is_unused = false;
            else
                mProcs[i].link.reset();
        }

        const bool ready = mResource->areCameraAndModelAndXlinkReady();
        if (is_unused && ready) {
            delete[] mProcs;
            mProcs = nullptr;
            mNumProcs = 0;

            delete mResource;
            mResource = nullptr;
            mState = 0;
            mCounter = 0;
            mIndex = -1;
        }
    }

    ++mCounter;
    sCurrentEventFlow = nullptr;
}

void EventFlow::initAndAllocResource(sead::Heap* heap, const sead::SafeString& name,
                                     const sead::SafeString& entry_point,
                                     const al::ByamlIter& event_info) {
    sCurrentEventFlow = this;

    mName = name;
    mEntryPointName = entry_point;
    mEventInfo = event_info;

    mResource = new (heap) EventResource(heap);
    mHeap = heap;
    mResource->mFlags |= 0x800;
    mFlag = false;
    mRefCount = 0;
    mState = 1;
    mCounter = 0;

    sCurrentEventFlow = nullptr;
}

bool EventFlow::loadEventResource(bool arg) {
    if (mResource)
        return mResource->load(arg);

    return true;
}

void EventFlow::unload(bool arg) {
    if (arg) {
        if (mFlag && mRefCount == 1) {
            // Build the event flow identifier (used for debug logging).
            sead::FormatFixedSafeString<128> name("%s<%s>", mName.cstr(), mEntryPointName.cstr());
            (void)name;
            return;
        }

        if (mRefCount <= 0 && ksys::getSceneStatus() != 4 &&
            !(Manager::instance()->getFlags() & 0x80000)) {
            // Build the event flow identifier (used for debug logging).
            sead::FormatFixedSafeString<128> name("%s<%s>", mName.cstr(), mEntryPointName.cstr());
            (void)name;
            return;
        }
    } else {
        mRefCount = 1;
    }

    if (--mRefCount == 0) {
        mIndex = 0;
        if (mResource)
            mResource->mFlags |= 0x40000;
    }
}

void EventFlow::setState3() {
    mState = 3;
    mCounter = 0;
}

void EventFlow::setState4() {
    mState = 4;
    mCounter = 0;
}

}  // namespace ksys::evt
