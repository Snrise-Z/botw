#include "KingSystem/Sound/sndBgmCtrlBehavior.h"

namespace ksys::snd {

BgmCtrlBehavior::BgmCtrlBehavior(const InitArg& arg) : Behavior(arg) {}

// This behavior issues its command on entry. It needs no per-frame update or cleanup.
bool BgmCtrlBehavior::init_(sead::Heap*) {
    return true;
}

void BgmCtrlBehavior::calc() {}

void BgmCtrlBehavior::leave() {}

void BgmCtrlBehavior::loadParams() {
    getF32(&mFadeTime, "FadeTime");
    getString(&mCtrlType, "CtrlType");
    getString(&mBgmName, "BgmName");
}

}  // namespace ksys::snd
