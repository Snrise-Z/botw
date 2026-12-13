#include "KingSystem/Sound/sndSound.h"

#include <heap/seadDisposer.h>
#include <heap/seadExpHeap.h>
#include <heap/seadFrameHeap.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Sound/sndUiSoundMgr.h"
#include "KingSystem/System/StageInfo.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace ksys::snd {

SEAD_SINGLETON_DISPOSER_IMPL(SoundResource)

SoundResource::~SoundResource() {
    mSoundResourceHeap->destroy();
    _30->destroy();
    if (mSoundDebugHeap)
        mSoundDebugHeap->destroy();
}

void SoundResource::init(sead::Heap* heap, sead::Heap* debug_heap, bool extra_large) {
    mSoundResourceHeap =
        sead::FrameHeap::create(extra_large ? 0x9583000 : 0x6383000, "SoundResource", heap, 0x1000,
                                sead::FrameHeap::cHeapDirection_Forward, false);
    if (debug_heap)
        mSoundDebugHeap = sead::ExpHeap::create(0x1E00000u, "SoundDebug", debug_heap, 0x1000,
                                                sead::ExpHeap::cHeapDirection_Forward, false);
}

// NON_MATCHING: the original materialises the empty handle as a function-local static object and
// copies it out, while this build constructs the zeroed handle directly in the return slot. The
// copy cannot be reproduced because xlink2::Handle has a deleted copy constructor.
xlink2::HandleSLink searchAndEmitSLink(ksys::act::Actor* actor, const char* asset_key_name,
                                       bool skip_check) {
    auto* effects = actor->getXLink();
    if (effects != nullptr && (!(effects->mFlags & 0x100) || skip_check) &&
        effects->mSLinkUserInstance != nullptr) {
        return static_cast<xlink2::UserInstanceSLink*>(effects->mSLinkUserInstance)
            ->searchAndEmit(asset_key_name);
    }

    return xlink2::HandleSLink{};
}

void emitActorGetDemoSound(const sead::SafeString& name) {
    SoundMgr::instance()->mUiSoundMgr->emitGetItemSound(name);
}

s64 getEnvTypeForXlink() {
    const sead::SafeString& map_type = StageInfo::getCurrentMapType();
    if (map_type == "MainField" || map_type == "GameTestField" || map_type == "AocField")
        return 1;

    if (map_type == "CDungeon")
        return 2;

    if (map_type == "MainFieldDungeon") {
        if (StageInfo::getCurrentMapName() == "EnduranceDungeon")
            return 1;
        return 3;
    }

    return 0;
}

}  // namespace ksys::snd