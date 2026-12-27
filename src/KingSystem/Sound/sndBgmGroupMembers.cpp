#include "KingSystem/Sound/sndBgmGroupMembers.h"

#include <prim/seadScopedLock.h>
#include "KingSystem/Sound/sndBgm.h"

namespace ksys::snd {

BgmGroupMembers::BgmGroupMembers() = default;

BgmGroupMembers::~BgmGroupMembers() {
    clear();
    mEntries.freeBuffer();
}

// NON_MATCHING: The compiler folds the 32-bit buffer size calculation and sign extension together.
void BgmGroupMembers::allocBuffer(s32 capacity, sead::Heap* heap) {
    if (capacity < 1)
        return;

    const s32 size = s32(mEntries.calculateWorkBufferSize(capacity));
    auto* buffer = new (heap, 8, std::nothrow) u8[size];
    if (buffer)
        mEntries.setBuffer(capacity, buffer);
}

inline BgmGroupMembers::Entry* BgmGroupMembers::findEntry(BgmType type) const {
    for (auto& entry : mEntries) {
        if (entry.bgm->getType() == type)
            return &entry;
    }
    return nullptr;
}

// NON_MATCHING: The lookup keeps both type indices in registers, reducing the stack frame
// and changing the stack slot used for the new player's arguments.
void BgmGroupMembers::acquire(BgmType type, sead::Heap* heap) {
    auto lock = sead::makeScopedLock(mCriticalSection);
    if (auto* entry = findEntry(type)) {
        ++entry->refCount;
    } else {
        createEntry({u32(type.value()), BgmSLinkUser::LoadMode::Async, heap});
    }
}

// NON_MATCHING: The inlined lookup compares the two BgmType values in registers instead of
// spilling and reloading their indices on the stack.
void BgmGroupMembers::release(BgmType type) {
    auto lock = sead::makeScopedLock(mCriticalSection);
    auto* entry = findEntry(type);
    if (entry && entry->refCount != 0)
        --entry->refCount;
}

// NON_MATCHING: Both type indices stay in registers instead of being reloaded from the stack.
Bgm* BgmGroupMembers::find(BgmType type) {
    auto lock = sead::makeScopedLock(mCriticalSection);
    auto* entry = findEntry(type);
    return entry ? entry->bgm : nullptr;
}

}  // namespace ksys::snd
