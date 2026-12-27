#include "KingSystem/ActorSystem/AS/ASList.h"

#include <basis/seadNew.h>
#include <cstring>
#include <prim/seadBitUtil.h>

#include "KingSystem/ActorSystem/AS/asPoseBuffer.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceASList.h"
#include "KingSystem/Resource/Actor/resResourceModelList.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModel.h"

namespace ksys::as {

SequenceTransition::SequenceTransition() = default;

void SequenceTransition::clearPoseUpdate() {
    mPoseUpdatePending = false;
}

// NON_MATCHING: the compiler combines the progress store from both duration branches with the
// previous weight store. Short transitions still leave the rate and pending update untouched.
void SequenceTransition::start(f32 duration) {
    // A negative duration finishes the previous transition before setting up the next one.
    if (duration < 0.0f)
        finish_();

    if (duration < 0.01f) {
        mProgress = 1.0f;
    } else {
        mRate = 1.0f / duration;
        mProgress = 0.0f;
        mPoseUpdatePending = true;
    }
    mPreviousWeight = mProgress;
    mBlendRatio = mProgress;
}

void SequenceTransition::update(f32 delta) {
    if (mBlendRatio >= 1.0f)
        return;

    mProgress += mRate * delta;
    if (mProgress >= 1.0f) {
        finish_();
        return;
    }

    f32 weight = mProgress;
    if (!mLinear) {
        if (mProgress < 0.5f) {
            const f32 t = 2.0f * mProgress;
            weight = t * t * 0.5f;
        } else {
            const f32 t = 2.0f * (1.0f - mProgress);
            weight = 1.0f - t * t * 0.5f;
        }
    }

    mBlendRatio = 1.0f - (1.0f - weight) / (1.0f - mPreviousWeight);
    mPreviousWeight = weight;
    mPoseUpdatePending = true;
}

void finalizeASWorkTable(WorkEntry* entry) {
    if (entry->mSlots != nullptr) {
        delete[] entry->mSlots;
        entry->mSlots = nullptr;
        entry->mSlotNum = 0;
    }

    if (entry->mSlotIndices != nullptr) {
        delete[] entry->mSlotIndices;
        entry->mSlotIndices = nullptr;
        entry->mSlotIndexNum = 0;
    }

    // The frame controllers are stored past an 8-byte header that holds their count.
    if (entry->mFrameCtrls != nullptr) {
        operator delete[](reinterpret_cast<u8*>(entry->mFrameCtrls) - 8);
        entry->mFrameCtrls = nullptr;
        entry->mFrameCtrlNum = 0;
    }
}

WorkEntry::WorkEntry()
    : mSlotNum(0), mSlots(nullptr), mFrameCtrlNum(0), mFrameCtrls(nullptr), mSlotIndexNum(0),
      mSlotIndices(nullptr), mResource(nullptr) {}

// The destructor and the free helper release the same resources.
WorkEntry::~WorkEntry() {
    finalizeASWorkTable(this);
}

// NON_MATCHING: the stores that initialise the members are scheduled in a different order; the
// values that are written are the same.
ASList::ASList()
    : mAnimDrivenMoveVec(sead::Vector3f::zero), mAnimDrivenRotVec(sead::Vector3f::zero) {
    memset(mNamesBuffer, 0, sizeof(mNamesBuffer));
    initSlotNames(mNamesBuffer);

    for (s32 i = 0; i < 0x43; ++i)
        mObjectIndices[i] = -1;
}

// NON_MATCHING: the two branches that release objects with the global delete operator share a
// single block and the last loop iteration is not duplicated, so the block layout and the code size
// differ; the behaviour is identical.
ASList::~ASList() {
    reset(true);

    mSequences.freeBuffer();
    mSequenceSets.freeBuffer();

    if (mPoseBuffer) {
        delete mPoseBuffer;
        mPoseBuffer = nullptr;
    }

    for (auto& handle : mHandles)
        handle.clear();
    mHandles.freeBuffer();

    for (s32 i = 0; i < 0x43; ++i) {
        const s32 index = mObjectIndices[i];
        if (index < 0)
            continue;

        if (i == 0x15) {
            operator delete(mObjects[index]);
            mObjects[index] = nullptr;
        } else if (i == 0x40) {
            delete static_cast<Object*>(mObjects[index]);
            mObjects[index] = nullptr;
        } else if (i >= 0x2c && i <= 0x3e) {
            delete static_cast<Object*>(mObjects[index]);
            mObjects[index] = nullptr;
        } else if (i == 0x42) {
            operator delete(mObjects[index]);
            mObjects[index] = nullptr;
        }
    }
    mObjects.freeBuffer();

    destroyObjectList(&mList178);
    destroyObjectList(&mList168);
}

// NON_MATCHING: promoting the slot to s32 explicitly zero-extends it and changes register
// allocation. ModelAnimation::Exec already supplies the zero-extended u16 slot.
void ASList::calculateBlendBoneWeight(gsys::ModelAnimation* animation, gsys::ModelNW* model,
                                      u16 skeletal_anm_index,
                                      nn::g3d::ICalculateBlendWeightCallback::CallbackArg& arg) {
    for (const auto* sequence : mSequences) {
        if (sequence->applyBoneWeight(arg, model, skeletal_anm_index))
            break;
    }
}

bool ASList::hasAS(const sead::SafeString& name) {
    sead::SafeString resolved_name;
    bool additional = false;
    const res::AS* resource = nullptr;
    return findAS_(name, &resolved_name, &additional, &resource, true) != nullptr;
}

void ASList::startAnimationMaybe(f32 blend_frames, f32 start_frame_ratio,
                                 const sead::SafeString& animation, int set_idx, int seq_idx,
                                 bool transition) {
    if (!mActor || set_idx >= mSequenceSets.size() ||
        seq_idx >= mSequenceSets[set_idx].mSequences.size())
        return;

    StartAnimationArg arg;
    arg.handle = findAS_(animation, &arg.name, &arg.additional, &arg.resource, false);
    arg.set_index = set_idx;
    arg.sequence_index = seq_idx;
    arg.blend_frames = blend_frames;
    arg.start_frame_ratio = start_frame_ratio;
    arg.transition = transition;
    if (arg.handle)
        startAnimation_(arg);
}

bool ASList::resetSequence(s32 seq_set_idx, s32 seq_idx, bool transition) {
    if (mSequenceSets.size() <= seq_set_idx)
        return false;

    auto& sequences = mSequenceSets[seq_set_idx].mSequences;
    if (sequences.size() <= seq_idx)
        return false;

    // A negative index falls back to the base pointer, which can be null for an empty set.
    Sequence* sequence =
        u32(seq_idx) < u32(sequences.size()) ? &sequences[seq_idx] : sequences.getBufferPtr();
    return sequence && sequence->reset(transition);
}

void ASList::resetAllSequences() {
    const s32 count = mSequenceSets.size();
    for (s32 i = 0; i < count; ++i)
        mSequenceSets[i].resetSequences();

    if (mPoseBuffer)
        mPoseBuffer->clearPose();
}

void ASList::updatePoseBlendState() {
    if (!mPoseBuffer)
        return;

    bool active = false;
    const s32 count = mSequenceSets.size();
    if (count > 0) {
        const f32 rate_all = mActor->getParam()->getRes().mASList->getCommon().rate_all.ref();
        for (s32 i = 0; i < count; ++i)
            active = mSequenceSets[i].updateTransition(rate_all) || active;
    }

    if (!active && mPoseBuffer)
        mPoseBuffer->clearPose();
}

void ASList::setModelEffectAmountAll(f32 amount) {
    for (s32 i = 0; i < mSequenceSets.size(); ++i) {
        for (s32 j = 0; j < mSequenceSets[i].mSequences.size(); ++j)
            mSequenceSets[i].mSequences[j].setModelEffectAmount(amount);
    }
}

s32 ASList::applyBasePartialAnmBoneTargets(bool reset_other_sequences) {
    const s32 count = mSequenceSets.size();
    s32 index = 0;
    if (isUsingBasePartialAnmBoneTargets()) {
        for (s32 i = 0; i < count; ++i) {
            if (!mSequenceSets[i].isMaterialAnmTarget()) {
                index = i;
                break;
            }
        }
        return index;
    }
    mAnimationFlags |= UsingBasePartialAnmBoneTargets;

    gsys::BoneAccessKey root;
    root.model_unit_index = 0;
    root.bone_index = 0;

    using BindFlag = nn::g3d::AnimObj::BindFlag;
    auto flag = BindFlag::BIND_FLAG_NONE;
    for (s32 i = 0; i < count; ++i) {
        if (mSequenceSets[i].isMaterialAnmTarget())
            continue;

        auto& set = mSequenceSets[i];
        if (set.mPartialAnm) {
            set.resetBindFlags();
            set.setBindFlag(root, flag, true);
            set.applyBindFlags(false);
        }

        if (flag == BindFlag::BIND_FLAG_ADD_PARTIAL && reset_other_sequences) {
            const s32 num_sequences = set.mSequences.size();
            for (s32 j = 0; j < num_sequences; ++j) {
                auto& sequence = set.mSequences[j];
                if (sequence.mFlags & Sequence::SkeletalAnmRequested)
                    sequence.reset(false);
            }
        } else {
            index = i;
        }
        flag = BindFlag::BIND_FLAG_ADD_PARTIAL;
    }
    return index;
}

bool ASList::applyPartialAnmBoneTargets() {
    const bool was_using_base = isUsingBasePartialAnmBoneTargets();
    mAnimationFlags &= ~UsingBasePartialAnmBoneTargets;

    const s32 count = mSequenceSets.size();
    for (s32 i = 0; i < count; ++i)
        applyPartialAnmBoneTargets(i);
    return was_using_base;
}

void ASList::applyPartialAnmBoneTargets(s32 anm_target_idx) {
    mSequenceSets[anm_target_idx].applyPartialAnmBoneTargets(
        mActor->getParam()->getRes().mModelList, anm_target_idx, mActor);
}

void ASList::resetPartialBindFlags(s32 anm_target_idx) {
    // The resource setting is queried, but the bind flags are reset unconditionally.
    mActor->getParam()->getRes().mModelList->isParticalEnable(anm_target_idx);
    mSequenceSets[anm_target_idx].resetBindFlags();
}

// NON_MATCHING: the local four-byte bone key is placed in a different stack slot. The lookup,
// first matching set and returned weight are unchanged.
f32 ASList::getBoneBindWeight(const sead::SafeString& bone_name) const {
    const auto key = sead::BitUtil::bitCast<gsys::BoneAccessKey>(mModel->searchBone(bone_name));
    const s32 count = mSequenceSets.size();
    for (s32 i = 0; i < count; ++i) {
        if (mSequenceSets[i].isBoneBound(key))
            return mSequenceSets[i].mBindWeight;
    }
    return 0.0f;
}

inline void ASList::updateAnimDrivenMotion_() {
    mAnimDrivenMoveVec = sead::Vector3f::zero;
    mAnimDrivenRotVec = sead::Vector3f::zero;
    const s32 count = mSequenceSets.size();
    for (s32 i = 0; i < count; ++i) {
        mSequenceSets[i].accumulateAnimDrivenMotion(&mAnimDrivenMoveVec, &mAnimDrivenRotVec,
                                                    mAnimDrivenBone);
    }
    mAnimationFlags |= AnimDrivenMotionCached;
}

sead::Vector3f& ASList::getAnimDrivenMoveVec() {
    if (!(mAnimationFlags & AnimDrivenMotionCached))
        updateAnimDrivenMotion_();
    return mAnimDrivenMoveVec;
}

sead::Vector3f& ASList::getAnimDrivenRotVec() {
    if (!(mAnimationFlags & AnimDrivenMotionCached))
        updateAnimDrivenMotion_();
    return mAnimDrivenRotVec;
}

bool ASList::isASFinished(s32 set_idx, s32 seq_idx) const {
    if (mSequenceSets.size() <= set_idx)
        return true;

    const SequenceSet& set = mSequenceSets[set_idx];
    if (set.mSequences.size() <= seq_idx)
        return true;

    // The index is clamped to the buffer base, so a negative index selects the first slot rather
    // than reading before the buffer.
    const Sequence* sequence = u32(seq_idx) < u32(set.mSequences.size()) ?
                                   &set.mSequences[seq_idx] :
                                   set.mSequences.getBufferPtr();
    if (sequence == nullptr)
        return true;

    return (sequence->mFlags & 1) != 0;
}

const sead::SafeString& ASList::getCurrentASName(s32 set_idx, s32 seq_idx) const {
    if (mSequenceSets.size() <= set_idx)
        return sead::SafeString::cEmptyString;

    const SequenceSet& set = mSequenceSets[set_idx];
    if (set.mSequences.size() <= seq_idx)
        return sead::SafeString::cEmptyString;

    // The index is clamped to the buffer base, so a negative index selects the first slot rather
    // than reading before the buffer.
    const Sequence* sequence = u32(seq_idx) < u32(set.mSequences.size()) ?
                                   &set.mSequences[seq_idx] :
                                   set.mSequences.getBufferPtr();
    if (sequence == nullptr)
        return sead::SafeString::cEmptyString;

    return sequence->getASName();
}

bool ASList::goLimpFromHeadShotMaybe(u32 object_id, const sead::SafeString& value, u32 /*unused*/) {
    const s32 index = mObjectIndices[object_id];
    if (index < 0)
        return false;

    // String selectors register a fixed 64-character buffer in the shared object table.
    static_cast<sead::FixedSafeString<64>*>(mObjects[index])->copy(value.cstr());
    return true;
}

// NON_MATCHING: the explicit low-six-bit mask keeps the shift defined for every nonnegative
// flag. The original relies on the variable shift using only those same six bits.
bool ASList::setObjectStateFlag(s32 /*state*/, s32 flag, bool on, s32 /*unused*/) {
    if (flag < 0)
        return false;

    const s32 index = mObjectIndices[0x42];
    if (index < 0)
        return false;

    auto* flags = static_cast<u64*>(mObjects[index]);
    if (!flags)
        return false;

    const u64 mask = 1ull << (flag & 63);
    if (on)
        *flags |= mask;
    else
        *flags &= ~mask;
    return true;
}

void ASList::setSequenceValue(s32 set_idx, s32 seq_idx, f32 value) {
    if (set_idx >= mSequenceSets.size())
        return;
    auto& sequences = mSequenceSets[set_idx].mSequences;
    if (seq_idx >= sequences.size())
        return;

    Sequence* sequence =
        u32(seq_idx) < u32(sequences.size()) ? &sequences[seq_idx] : sequences.getBufferPtr();
    if (sequence)
        sequence->setFrameRatio(value, true);
}

bool ASList::setObjectValue(s32 object_id, s32 /*flags*/, f32 value) {
    const s8 index = mObjectIndices[object_id];
    if (index < 0)
        return false;

    // The slots of mObjects hold either an object pointer or, for float selectors, a value.
    *reinterpret_cast<f32*>(&mObjects[index]) = value;
    return true;
}

bool ASList::collectASEvents(ASEventList* events, s32 id, s32 seq_set_idx, s32 seq_idx,
                             bool (*func)(void*, const void*, s32, bool), s64 sequence_offset,
                             bool only_active) const {
    events->mCount = 0;

    if (mSequenceSets.size() <= seq_set_idx)
        return false;

    const SequenceSet& set = mSequenceSets[seq_set_idx];
    if (set.mSequences.size() <= seq_idx)
        return false;

    // The index is clamped to the buffer base, so a negative index selects the first slot rather
    // than reading before the buffer.
    const Sequence* sequence = u32(seq_idx) < u32(set.mSequences.size()) ?
                                   &set.mSequences[seq_idx] :
                                   set.mSequences.getBufferPtr();
    if (sequence == nullptr)
        return false;

    void* entry = const_cast<u8*>(reinterpret_cast<const u8*>(sequence)) + (sequence_offset >> 1);

    if (sequence_offset & 1) {
        void* object = *reinterpret_cast<void**>(entry);
        func = *reinterpret_cast<bool (**)(void*, const void*, s32, bool)>(
            reinterpret_cast<u8*>(object) + reinterpret_cast<s64>(func));
    }

    return func(entry, events, id, only_active);
}

// NON_MATCHING: pure codegen difference. The original peels the first iteration of each sequence
// loop (the index-0 access is known to be in range, so only the later iterations need the bounds
// clamp), while our build keeps the clamp in the loop body; the loop structure and stack frame
// therefore differ (404 vs 472 bytes). The iteration order, the calls and the returned values are
// identical.
bool ASList::invokeSequenceCallbackOnAnySequence(s32 id, const void* arg,
                                                 bool (*func)(void*, const void*, s32, bool),
                                                 s64 sequence_offset, bool only_active) const {
    if (sequence_offset & 1) {
        // The low bit of the offset signals that the callback is a byte offset into the object's
        // vtable rather than a function pointer.
        for (s32 set_idx = 0; set_idx < mSequenceSets.size(); ++set_idx) {
            const SequenceSet& set = mSequenceSets[set_idx];

            for (s32 seq_idx = 0; seq_idx < set.mSequences.size(); ++seq_idx) {
                void* entry =
                    const_cast<u8*>(reinterpret_cast<const u8*>(&set.mSequences[seq_idx])) +
                    (sequence_offset >> 1);

                void* object = *reinterpret_cast<void**>(entry);
                auto callback = *reinterpret_cast<bool (**)(void*, const void*, s32, bool)>(
                    reinterpret_cast<u8*>(object) + reinterpret_cast<s64>(func));

                if (callback(entry, arg, id, only_active))
                    return true;
            }
        }
    } else {
        for (s32 set_idx = 0; set_idx < mSequenceSets.size(); ++set_idx) {
            const SequenceSet& set = mSequenceSets[set_idx];

            for (s32 seq_idx = 0; seq_idx < set.mSequences.size(); ++seq_idx) {
                void* entry =
                    const_cast<u8*>(reinterpret_cast<const u8*>(&set.mSequences[seq_idx])) +
                    (sequence_offset >> 1);

                if (func(entry, arg, id, only_active))
                    return true;
            }
        }
    }

    return false;
}

void ASList::invokeSequenceFunction(s32 seq_set_idx, s32 seq_idx, void (Sequence::*func)(f32),
                                    f32 value) {
    Sequence* sequence = nullptr;
    if (seq_set_idx < mSequenceSets.size()) {
        SequenceSet& set = mSequenceSets[seq_set_idx];
        if (seq_idx < set.mSequences.size())
            sequence = &set.mSequences[seq_idx];
    }

    if (!sequence)
        return;

    (sequence->*func)(value);
}

f32 ASList::getSequenceValue(s32 seq_set_idx, s32 seq_idx, f32 (*callback)(void*),
                             s64 sequence_offset) {
    Sequence* sequence = nullptr;
    if (seq_set_idx < mSequenceSets.size()) {
        SequenceSet& set = mSequenceSets[seq_set_idx];
        if (seq_idx < set.mSequences.size())
            sequence = &set.mSequences[seq_idx];
    }

    if (!sequence)
        return 0.0f;

    void* object = reinterpret_cast<u8*>(sequence) + (sequence_offset >> 1);
    if (sequence_offset & 1) {
        // The low bit of the offset signals that the callback is a byte offset into the object's
        // vtable rather than a function pointer.
        auto* vtable = *reinterpret_cast<void***>(object);
        callback = reinterpret_cast<f32 (*)(void*)>(*reinterpret_cast<void**>(
            reinterpret_cast<u8*>(vtable) + reinterpret_cast<uintptr_t>(callback)));
    }

    return callback(object);
}

bool ASList::invokeSequenceFunction(s32 seq_set_idx, s32 seq_idx,
                                    bool (Sequence::*func)() const) const {
    const Sequence* sequence = nullptr;
    if (seq_set_idx < mSequenceSets.size()) {
        const SequenceSet& set = mSequenceSets[seq_set_idx];
        if (seq_idx < set.mSequences.size())
            sequence = &set.mSequences[seq_idx];
    }

    if (!sequence)
        return false;

    return (sequence->*func)();
}

}  // namespace ksys::as
