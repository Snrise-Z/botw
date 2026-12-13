#include "KingSystem/Sound/sndBgm.h"

#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Sound/sndSilenceBgm.h"

namespace ksys::snd {

// NON_MATCHING: instruction scheduling only. The stores that initialise the base's fields are
// emitted in a different order (the flag-handle store is moved after the pointer stores).
SilenceBgm::SilenceBgm(const BgmArg& arg) {
    _8 = false;
    mType = arg.type;
    mBgmSilencer = nullptr;
    mBgmSilencerS = nullptr;
    _20 = false;
    mFlagHandle = gdt::InvalidHandle;
    mFlagHandle = gdt::Manager::instance()->getBoolHandle("AnimalMaster_Appearance");
    init(arg);
}

}  // namespace ksys::snd
