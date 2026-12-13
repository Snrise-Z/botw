#include "KingSystem/Sound/sndSoundXLinkUserEntry.h"

#include "KingSystem/Sound/sndResourceList.h"
#include "KingSystem/Sound/sndResourceManager.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

SoundXLinkUserEntry::~SoundXLinkUserEntry() {
    if (mResourceList) {
        SoundMgr::instance()->getResourceManager()->releaseResource(mResourceList);
        if (mUserInstance)
            mUserInstance->setAssetInfoReader(nullptr);
        mResourceList = nullptr;
        mState = 0;
    }

    if (mUserInstance) {
        mUserInstance->destroy();
        mUserInstance = nullptr;
    }
}

}  // namespace ksys::snd
