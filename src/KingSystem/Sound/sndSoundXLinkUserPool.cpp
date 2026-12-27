#include "KingSystem/Sound/sndSoundXLinkUserPool.h"

#include <prim/seadScopedLock.h>
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Sound/sndSoundXLinkUserEntry.h"

namespace ksys::snd {

SoundXLinkUserPool::SoundXLinkUserPool() = default;

SoundXLinkUserPool::~SoundXLinkUserPool() {
    finalize();
}

// NON_MATCHING: the loop carries the name and entry strides in opposite registers and
// schedules the independent entry buffer and size loads in reverse order.
void SoundXLinkUserPool::init(const sead::Buffer<const char*>& names,
                              const xlink::PropertyTable* properties, sead::Heap* heap) {
    if (mEntries.isBufferReady() || names.size() <= 0)
        return;

    mEntries.tryAllocBuffer(names.size(), heap);
    for (s32 i = 0; i < names.size(); ++i) {
        const char* name = names[i];
        if (!name)
            continue;
        auto& entry = mEntries[i];
        entry.mUserInstance = createSLinkUserInstance(name, heap, nullptr, nullptr, properties);
        if (entry.mUserInstance)
            entry.mUserInstance->sleep();
    }
}

void SoundXLinkUserPool::calc() {
    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries[i];
        entry.updateLoading();
        if (entry.mRefCount > 0) {
            if (auto* user = entry.mUserInstance) {
                user->preCalc();
                user->postCalc();
            }
        }
    }
}

SoundXLinkUserEntry* SoundXLinkUserPool::acquireUser(const sead::SafeString& name) {
    if (name.isEmpty() || !mEntries.isBufferReady())
        return nullptr;

    for (s32 i = 0; i < mEntries.size(); ++i) {
        auto& entry = mEntries[i];
        if (!entry.mUserInstance || name != entry.mUserInstance->getUserName())
            continue;
        sead::ScopedLock<sead::CriticalSection> lock(&entry.mCriticalSection);
        if (entry.mRefCount == 0) {
            if (entry.mUserInstance)
                entry.mUserInstance->setIsActive(true);
            entry.requestLoad();
        }
        ++entry.mRefCount;
        return &entry;
    }
    return nullptr;
}

}  // namespace ksys::snd
