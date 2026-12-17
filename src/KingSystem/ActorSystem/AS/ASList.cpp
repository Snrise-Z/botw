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

bool ASList::isSequenceFinished(s32 seq_set_idx, s32 seq_idx) {
    Sequence* sequence = nullptr;
    if (seq_set_idx < mSequenceSets.size()) {
        SequenceSet& set = mSequenceSets[seq_set_idx];
        if (seq_idx < set.mSequences.size())
            sequence = &set.mSequences[seq_idx];
    }

    if (!sequence)
        return true;

    return sequence->mFlags.isOnBit(0);
}

// NON_MATCHING: pure codegen difference. The values that stay live across the callback call are
// assigned to a different set of registers: the original spills the sequence list pointer to the
// stack while ours keeps it in a callee-saved register, which changes the stack frame size and the
// points where the loop bounds are reloaded. The iteration order, the calls and the returned values
// are identical.
bool ASList::invokeSequenceCallbackOnAnySequence(s32 id, const void* arg,
                                                 bool (*func)(void*, const void*, s32, bool),
                                                 s64 sequence_offset, bool only_active) const {
    for (s32 seq_set_idx = 0; seq_set_idx < mSequenceSets.size(); ++seq_set_idx) {
        const SequenceSet& set = mSequenceSets[seq_set_idx];
        for (s32 seq_idx = 0; seq_idx < set.mSequences.size(); ++seq_idx) {
            auto* sequence = const_cast<Sequence*>(&set.mSequences[seq_idx]);
            void* object = reinterpret_cast<u8*>(sequence) + (sequence_offset >> 1);
            auto callback = func;
            if (sequence_offset & 1) {
                // The low bit of the offset signals that the callback is a byte offset into the
                // object's vtable rather than a function pointer.
                auto* vtable = *reinterpret_cast<void***>(object);
                callback = reinterpret_cast<bool (*)(void*, const void*, s32, bool)>(
                    *reinterpret_cast<void**>(reinterpret_cast<u8*>(vtable) +
                                              reinterpret_cast<uintptr_t>(callback)));
            }

            if (callback(object, arg, id, only_active))
                return true;
        }
    }

    return false;
}

f32 ASList::getSequenceValue(s32 a, s32 b, f32 (*callback)(void*), s64 offset) {
    Sequence* sequence = nullptr;
    if (a < mSequenceSets.size()) {
        SequenceSet& set = mSequenceSets[a];
        if (b < set.mSequences.size())
            sequence = &set.mSequences[b];
    }

    if (!sequence)
        return 0.0f;

    void* object = reinterpret_cast<u8*>(sequence) + (offset >> 1);
    if (offset & 1) {
        // The low bit of the offset signals that the callback is a byte offset into the object's
        // vtable rather than a function pointer.
        auto* vtable = *reinterpret_cast<void***>(object);
        callback = reinterpret_cast<f32 (*)(void*)>(*reinterpret_cast<void**>(
            reinterpret_cast<u8*>(vtable) + reinterpret_cast<uintptr_t>(callback)));
    }

    return callback(object);
}

}  // namespace ksys::as
