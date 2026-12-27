#include "KingSystem/ActorSystem/AS/asAnmBindContext.h"

#include <container/seadPtrArray.h>
#include <math/seadMathCalcCommon.h>

#include "gsys/gsysModel.h"
#include "gsys/gsysModelAnimation.h"

namespace ksys::as {

AnmBindContext::AnmBindContext() = default;

void AnmBindContext::requestSkeletalAnm(const SkeletalKey* key, WorkEntry::Slot* slot, f32 frame,
                                        bool retarget_no_correct) {
    if (mRequestCount >= mRequests.size())
        return;

    auto& request = mRequests[mRequestCount];
    ++mRequestCount;
    request.mSequence = mSequence;
    request.mKey = key;
    request.mSlot = slot;
    request.mWeight = mSequenceWeight * slot->mWeight;
    request.mFrame = frame;
    request.mSourceIndex = mSourceIndex;
    request.mPartialAnm = mPartialAnm;
    request.mBoneParams = mBoneParams;
    request.mRetargetNoCorrect = retarget_no_correct;
    request.mBoneBlendPhase = mBoneBlendPhase;

    // The second child shares the first child's highest priority, not its actual blend weight.
    if (mBoneBlendPhase == BoneBlendPhase::SecondChild) {
        request.mPriority = mFirstChildMaxWeight;
    } else {
        request.mPriority = request.mWeight;
        if (mBoneBlendPhase == BoneBlendPhase::FirstChild)
            mFirstChildMaxWeight = sead::Mathf::max(mFirstChildMaxWeight, request.mWeight);
    }
}

void AnmBindContext::beginBoneBlend(res::ASSetting::BoneParams* params) {
    mBoneParams = params;
    mBoneBlendPhase = BoneBlendPhase::FirstChild;
    mFirstChildMaxWeight = 0.0f;
}

void AnmBindContext::endBoneBlend() {
    mBoneParams = nullptr;
    mBoneBlendPhase = BoneBlendPhase::None;
    mFirstChildMaxWeight = 0.0f;
}

// NON_MATCHING: the inlined SEAD sort has an extra range check. Clang preserves the unused
// register bits above the 32-bit key and spills the split slot. Only positive weights reach
// the sum, whose operands are reversed without changing the order of accumulation.
s32 AnmBindContext::bindSkeletalAnms(gsys::Model* model, ASList* list) {
    auto* animation = model->getAnimation();
    if (!animation)
        return 0;

    // Only sort the pointers for eviction. The surviving requests must keep their source order.
    auto& slots = animation->getSkeletalAnmSlots();
    const s32 excess = mRequestCount - slots.size();
    if (excess > 0) {
        sead::FixedPtrArray<Request, MaxRequests> sorted;
        for (s32 i = 0; i < mRequestCount; ++i)
            sorted.pushBack(&mRequests[i]);
        sorted.sort();
        for (s32 i = 0; i < excess; ++i)
            sorted[i]->mWeight = -1.0f;
    }

    ASList::SequenceSet* set = nullptr;
    f32 bind_weight = 0.0f;
    Sequence* blend_sequence = nullptr;
    res::ASSetting::BoneParams* params = nullptr;
    s32 source_index = -1;
    s32 first_slot = -1;
    s32 split_slot = -1;
    s32 slot = 0;
    for (s32 i = 0; i < mRequestCount; ++i) {
        const auto& request = mRequests[i];
        if (!(request.mWeight > 0.0f)) {
            request.mSlot->mModelAnmSlot = -1;
            continue;
        }

        if (request.mSequence && set != request.mSequence->mSequenceSet) {
            if (set)
                set->mBindWeight = sead::Mathf::clampMax(bind_weight, 1.0f);
            set = static_cast<ASList::SequenceSet*>(request.mSequence->mSequenceSet);
            bind_weight = 0.0f;
        }

        const f32 weight = request.mWeight;
        if (!request.mRetargetNoCorrect)
            bind_weight += weight;

        const f32 frame = request.mFrame;
        animation->setSkeletalAnmByKey(slot, *request.mKey, request.mPartialAnm);
        slots[slot].mWeight = weight;
        slots[slot].mAnimObj.mFrameCtrl->setFrame(frame);
        request.mSlot->mModelAnmSlot = s8(slot);
        if (request.mSequence)
            request.mSequence->mFlags |= Sequence::SkeletalAnmBound;

        // A bone blend range cannot span two sequences or two sources of the same sequence.
        if (blend_sequence &&
            (source_index != request.mSourceIndex || blend_sequence != request.mSequence)) {
            blend_sequence->setBoneWeightRange(first_slot, split_slot, slot, source_index, params);
            blend_sequence = nullptr;
            params = nullptr;
            source_index = -1;
        }
        if (request.mBoneBlendPhase == BoneBlendPhase::FirstChild) {
            if (!blend_sequence) {
                first_slot = slot;
                split_slot = -1;
                source_index = request.mSourceIndex;
                blend_sequence = request.mSequence;
                params = request.mBoneParams;
            }
        } else if (request.mBoneBlendPhase == BoneBlendPhase::SecondChild && split_slot < 0) {
            split_slot = slot;
        }
        ++slot;
    }

    if (set)
        set->mBindWeight = sead::Mathf::clampMax(bind_weight, 1.0f);
    if (blend_sequence)
        blend_sequence->setBoneWeightRange(first_slot, split_slot, slot, source_index, params);
    return slot;
}

}  // namespace ksys::as
