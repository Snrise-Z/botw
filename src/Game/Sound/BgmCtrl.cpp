#include "Game/Sound/BgmCtrl.h"

#include "KingSystem/Sound/sndSound.h"

namespace uking {

inline BgmCtrl::BgmCtrl() {
    ksys::snd::SoundMgr::instance()->mBgmCtrl = this;
}

SEAD_SINGLETON_DISPOSER_IMPL(BgmCtrl)

}  // namespace uking
