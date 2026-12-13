#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, and the original createInstance does more than the macro's
// version (it initializes SoundMgr's members), so only the disposer is emitted here.
SoundMgr* SoundMgr::sInstance = nullptr;
SoundMgr::SingletonDisposer_* SoundMgr::SingletonDisposer_::sStaticDisposer = nullptr;

SoundMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~SoundMgr();
        sInstance = nullptr;
    }
}

}  // namespace ksys::snd
