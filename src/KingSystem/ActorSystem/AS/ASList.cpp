#include "KingSystem/ActorSystem/AS/ASList.h"

#include <basis/seadNew.h>
#include <cstring>

#include "KingSystem/Utils/Types.h"

namespace ksys::as {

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
      mSlotIndices(nullptr), _30(0) {}

// The destructor and the free helper release the same resources.
WorkEntry::~WorkEntry() {
    finalizeASWorkTable(this);
}

// NON_MATCHING: the stores that initialise the members are scheduled in a different order; the
// values that are written are the same.
ASList::ASList() : mVecA(sead::Vector3f::zero), mVecB(sead::Vector3f::zero) {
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
