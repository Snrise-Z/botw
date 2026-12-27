#include "KingSystem/Sound/sndSoundXLinkUserEntry.h"

#include "KingSystem/Sound/sndResourceList.h"
#include "KingSystem/Sound/sndSoundXLinkUserPool.h"

namespace ksys::snd {

SoundXLinkUserEntry::~SoundXLinkUserEntry() {
    finalize();
}

// The pool shuts the users down in forward order before destroying the entry array.
void SoundXLinkUserPool::finalize() {
    if (!mEntries.isBufferReady())
        return;
    for (s32 i = 0; i < mEntries.size(); ++i)
        mEntries[i].finalize();
    mEntries.freeBuffer();
}

// NON_MATCHING: the compiler merges the final Idle and Ready state stores into one store
// after the load result branches. Both readiness tests use only the Ready bit.
void SoundXLinkUserEntry::updateLoading() {
    if (!mUserInstance || !mResourceList || mResourceList->isReady())
        return;

    const char* name = mUserInstance->getUserName();
    if (!name)
        return;

    auto* mgr = SoundMgr::instance()->getResourceManager();
    if (!mResourceList->loadBars(name, nullptr))
        return;

    // The load has finished, not necessarily successfully.
    if (!mResourceList->isReady()) {
        mgr->releaseResource(mResourceList);
        mResourceList = nullptr;
        mState = LoadState::Idle;
        return;
    }
    mUserInstance->setAssetInfoReader(mResourceList);
    mState = LoadState::Ready;
}

}  // namespace ksys::snd
