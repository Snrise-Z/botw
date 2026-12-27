#pragma once

#include <basis/seadTypes.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Sound/sndResourceManager.h"
#include "KingSystem/Sound/sndSound.h"
#include "KingSystem/Utils/Types.h"
#include "xlink2/xlink2UserInstanceSLink.h"

namespace ksys::snd {

class ResourceList;

/// An XLink user instance used for sound, together with the resource list it was loaded from.
class SoundXLinkUserEntry {
public:
    virtual ~SoundXLinkUserEntry();

    bool isReady() const { return mState == LoadState::Ready; }
    const char* getUserName() const {
        return mUserInstance ? mUserInstance->getUserName() : nullptr;
    }

private:
    friend class SLinkSoundEmitter;
    friend class SoundXLinkUserPool;

    enum class LoadState : s32 { Idle, Loading, Ready };

    /// 0x7101049824: request the named user's bars on the resource manager's work heap.
    bool requestLoad();
    void updateLoading();

    // Releasing the last emitter reference unloads the assets, but keeps the user for reuse.
    void releaseResources() {
        if (!mResourceList)
            return;
        SoundMgr::instance()->getResourceManager()->releaseResource(mResourceList);
        if (mUserInstance)
            mUserInstance->setAssetInfoReader(nullptr);
        mResourceList = nullptr;
        mState = LoadState::Idle;
    }

    void finalize() {
        releaseResources();
        if (mUserInstance) {
            mUserInstance->destroy();
            mUserInstance = nullptr;
        }
    }

    xlink2::UserInstanceSLink* mUserInstance = nullptr;  // 0x08
    ResourceList* mResourceList = nullptr;               // 0x10
    LoadState mState = LoadState::Idle;                  // 0x18
    s32 mRefCount = 0;                                   // 0x1c
    sead::CriticalSection mCriticalSection;              // 0x20
};
KSYS_CHECK_SIZE_NX150(SoundXLinkUserEntry, 0x60);

}  // namespace ksys::snd
