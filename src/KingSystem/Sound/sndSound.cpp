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

SoundMgr* SoundMgr::sInstance = nullptr;
SoundMgr::SingletonDisposer_* SoundMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, which are not decompiled yet and would not match.
SoundMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~SoundMgr();
        sInstance = nullptr;
    }
}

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