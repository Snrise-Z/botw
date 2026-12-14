#include <aal/SoundSourceUnifier.h>

#include <cstddef>
#include <new>

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <prim/seadPtrUtil.h>

#include <aal/Arbiter.h>
#include <aal/SystemAccessor.h>

namespace aal {

SoundSourceUnifierSource* SoundSourceUnifier::toSource(sead::ListNode* node) {
    return static_cast<SoundSourceUnifierSource*>(
        sead::PtrUtil::addOffset(node, -offsetof(SoundSourceUnifierSource, mListNode)));
}

SoundSourceUnifierTarget* SoundSourceUnifier::toTarget(sead::ListNode* node) {
    return static_cast<SoundSourceUnifierTarget*>(
        sead::PtrUtil::addOffset(node, -offsetof(SoundSourceUnifierTarget, mListNode)));
}

// NON_MATCHING: the source and target free-list count stores are emitted in the opposite order.
// Only instruction scheduling differs.
SoundSourceUnifier::SoundSourceUnifier() {}

SoundSourceUnifier::~SoundSourceUnifier() {
    finalize();
}

void SoundSourceUnifier::initialize(const InitializeArg& arg, sead::Heap* heap) {
    if (mInitialized)
        return;

    const s32 sourceNum = arg.mSourceNum;
    if (sourceNum - 1 >= 0) {
        u8* pool = sead::AllocBuffer(sourceNum * sizeof(SoundSourceUnifierSource), heap,
                                     alignof(SoundSourceUnifierSource));
        if (pool != nullptr) {
            mSourceFreeList.setWork(pool, static_cast<s32>(sizeof(SoundSourceUnifierSource)),
                                    sourceNum);
            mSourceNum = sourceNum;
        }
    }

    const s32 targetNum = arg.mTargetNum;
    if (targetNum - 1 >= 0) {
        u8* pool = sead::AllocBuffer(targetNum * sizeof(SoundSourceUnifierTarget), heap,
                                     alignof(SoundSourceUnifierTarget));
        if (pool != nullptr) {
            mTargetFreeList.setWork(pool, static_cast<s32>(sizeof(SoundSourceUnifierTarget)),
                                    targetNum);
            mTargetNum = targetNum;
        }
    }

    mInitialized = true;
}

// NON_MATCHING: the free-list reset addresses the count through the free-list base register instead
// of through the unifier, and the source/target node fixup stores are scheduled around the list
// erase differently. Only register allocation and instruction scheduling differ.
void SoundSourceUnifier::finalize() {
    if (!mInitialized)
        return;

    sead::ListNode* targetNode = mTargetList.startNode();
    SoundSourceUnifierTarget* target = toTarget(targetNode);
    SoundSourceUnifierTarget* const targetEnd = toTarget(mTargetList.endNode());
    while (target != targetEnd) {
        targetNode = targetNode->next();
        target->finalize();
        target = toTarget(targetNode);
    }

    if (mSourceFreeList.work() != nullptr) {
        sead::ListNode* sourceNode = mSourceList.startNode();
        sead::ListNode* const sourceEnd = mSourceList.endNode();
        while (sourceNode != sourceEnd) {
            sead::ListNode* const next = sourceNode->next();
            mSourceList.eraseNode(sourceNode);
            SoundSourceUnifierSource* source = toSource(sourceNode);
            source->~SoundSourceUnifierSource();
            mSourceFreeList.free(source);
            sourceNode = next;
        }

        delete[] static_cast<u8*>(mSourceFreeList.work());
        mSourceNum = 0;
        mSourceFreeList.reset();
    }

    if (mTargetFreeList.work() != nullptr) {
        sead::ListNode* freeNode = mTargetList.startNode();
        sead::ListNode* const freeEnd = mTargetList.endNode();
        while (freeNode != freeEnd) {
            sead::ListNode* const next = freeNode->next();
            mTargetList.eraseNode(freeNode);
            SoundSourceUnifierTarget* freeTarget = toTarget(freeNode);
            freeTarget->~SoundSourceUnifierTarget();
            mTargetFreeList.free(freeTarget);
            freeNode = next;
        }

        delete[] static_cast<u8*>(mTargetFreeList.work());
        mTargetNum = 0;
        mTargetFreeList.reset();
    }

    mInitialized = false;
}

// NON_MATCHING: the target and source loop bookkeeping keeps the current and the next node in
// different registers and orders the node fixup stores differently. Only register allocation and
// instruction scheduling differ.
void SoundSourceUnifier::calc() {
    mCriticalSection.lock();

    sead::ListNode* node = mTargetList.startNode();
    SoundSourceUnifierTarget* target = toTarget(node);
    SoundSourceUnifierTarget* const targetEnd = toTarget(mTargetList.endNode());
    while (target != targetEnd) {
        sead::ListNode* const next = node->next();

        if (target->isActive()) {
            target->calc();
        } else {
            sead::OffsetList<SoundSourceUnifierSource>::robustIterator it =
                target->mSourceList.robustBegin();
            sead::OffsetList<SoundSourceUnifierSource>::robustIterator itEnd =
                target->mSourceList.robustEnd();
            while (it != itEnd) {
                SoundSourceUnifierSource* source = &*it;
                if (source->mSoundSource != nullptr)
                    source->mSoundSource->execOnFianlizeSoundSourceUnifierSource();
                target->removeSource(source);
                source->finalize();
                mSourceList.eraseNode(&source->mListNode);
                source->~SoundSourceUnifierSource();
                mSourceFreeList.free(source);
                ++it;
            }

            target->finalize();
            mTargetList.eraseNode(node);
            target->~SoundSourceUnifierTarget();
            mTargetFreeList.free(target);
        }

        node = next;
        target = toTarget(node);
    }

    mCriticalSection.unlock();
}

// NON_MATCHING: the target search keeps the match state and the source/target nodes in different
// registers and emits the "matched but empty" check in a different order, so the control flow graph
// and the register allocation differ. The behaviour is identical: a matching target with at least
// one source is reused, otherwise a new target is created.
SoundSourceUnifierSource* SoundSourceUnifier::allocSource(SoundSource* soundSource) {
    if (!mInitialized)
        return nullptr;

    mCriticalSection.lock();

    if (mSourceList.size() >= mSourceNum) {
        mCriticalSection.unlock();
        return nullptr;
    }

    SoundSourceUnifierSource* source =
        static_cast<SoundSourceUnifierSource*>(mSourceFreeList.alloc());
    new (source) SoundSourceUnifierSource();
    source->mListNode = {};
    mSourceList.pushBack(&source->mListNode);
    if (source == nullptr) {
        mCriticalSection.unlock();
        return nullptr;
    }

    source->initialize(soundSource);

    SoundSourceUnifierCondition condition;
    if (soundSource->getAssetName() != nullptr)
        condition.mName.copy(soundSource->getAssetName());
    condition.mSoundGroup = soundSource->mSoundGroup;
    if (soundSource->isLooped())
        condition.mArbiterFrame = 0;
    else
        condition.mArbiterFrame = SystemAccessor::getArbiter()->getFrame();

    SoundSourceUnifierTarget* target = nullptr;
    sead::ListNode* node = mTargetList.startNode();
    SoundSourceUnifierTarget* const targetEnd = toTarget(mTargetList.endNode());
    for (SoundSourceUnifierTarget* candidate = toTarget(node); candidate != targetEnd;
         candidate = toTarget(node)) {
        node = node->next();

        if (candidate->mCondition.mName == condition.mName &&
            candidate->mCondition.mArbiterFrame == condition.mArbiterFrame &&
            candidate->mCondition.mSoundGroup == condition.mSoundGroup) {
            if (candidate->mSourceList.size() != 0) {
                target = candidate;
                break;
            }
        }
    }

    if (target == nullptr) {
        if (mTargetList.size() >= mTargetNum) {
            mCriticalSection.unlock();
            return nullptr;
        }

        target = static_cast<SoundSourceUnifierTarget*>(mTargetFreeList.alloc());
        new (target) SoundSourceUnifierTarget();
        target->mListNode = {};
        mTargetList.pushBack(&target->mListNode);
        if (target == nullptr) {
            mCriticalSection.unlock();
            return nullptr;
        }

        target->initialize(condition);

        SoundSource::SetupInfo setupInfo;
        setupInfo.mSoundGroup = soundSource->mSoundGroup;
        setupInfo.mOverride = nullptr;
        setupInfo.mFlags = soundSource->mFlags;

        const s32 result = target->startSound(*soundSource->getAssetInfo(), &setupInfo);
        if (result < 1) {
            target->setParamsFromSoundSourceFirst(soundSource);
        } else {
            target->finalize();
            mTargetList.eraseNode(&target->mListNode);
            target->~SoundSourceUnifierTarget();
            mTargetFreeList.free(target);

            source->finalize();
            mSourceList.eraseNode(&source->mListNode);
            source->~SoundSourceUnifierSource();
            mSourceFreeList.free(source);

            mCriticalSection.unlock();
            return nullptr;
        }
    }

    target->addSource(source);
    source->mTarget = target;
    mCriticalSection.unlock();
    return source;
}

void SoundSourceUnifier::freeSource(SoundSourceUnifierSource* source, f32 fadeOut) {
    if (!mInitialized)
        return;

    mCriticalSection.lock();

    SoundSourceUnifierTarget* target = source->mTarget;
    if (target != nullptr) {
        target->removeSource(source);
        if (target->mSourceList.size() == 0)
            target->stopSound(fadeOut);
    }

    source->finalize();
    mSourceList.eraseNode(&source->mListNode);
    source->~SoundSourceUnifierSource();
    mSourceFreeList.free(source);

    mCriticalSection.unlock();
}

}  // namespace aal
