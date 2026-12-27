#include "KingSystem/Sound/sndAudioResource.h"

#include <aal/Arbiter.h>
#include <aal/AudioResource.h>
#include <aal/SystemAccessor.h>
#include "KingSystem/Sound/sndResourceManager.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

// NON_MATCHING: Clang merges the archive and BARS size loads into a single 32-bit temporary
// before widening the byte count for the arbiter, instead of widening in each branch.
AudioResource::~AudioResource() {
    if (mResource) {
        if (auto* arbiter = aal::SystemAccessor::getArbiter()) {
            const auto range = mResource->getDataRange();
            arbiter->execOnDestroyWaveAsset(reinterpret_cast<u64>(range.data), range.size, true,
                                            true);
        }
        if (auto* mgr = SoundMgr::instance())
            mgr->getResourceManager()->onAudioResourceDestroyed(mResource);

        delete mResource;
        mResource = nullptr;
    }
}

void AudioResource::setFilename(const sead::SafeString& filename) {
    mFilename = filename;
    mResource->setFilename(&mFilename);
}

bool AudioResource::parse_(u8* data, size_t size, sead::Heap* heap) {
    mResource = aal::AudioResource::create(data, u32(size), heap, sead::SafeString::cEmptyString);
    if (auto* mgr = SoundMgr::instance())
        mgr->getResourceManager()->onAudioResourceCreated(mResource);
    return true;
}

bool AudioResource::readAssetInfo(aal::AssetInfo* info, const sead::SafeString& name) {
    return mResource && mResource->readAssetInfo(info, name);
}

}  // namespace ksys::snd
