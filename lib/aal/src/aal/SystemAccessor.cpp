#include "aal/SystemAccessor.h"

#include "aal/System.h"

namespace aal {

System* SystemAccessor::getSystem() {
    return System::instance();
}

Settings* SystemAccessor::getSettings() {
    System* system = System::instance();
    return system ? system->mSettings : nullptr;
}

GroupMgr* SystemAccessor::getGroupMgr() {
    System* system = System::instance();
    return system ? system->mGroupMgr : nullptr;
}

Arbiter* SystemAccessor::getArbiter() {
    System* system = System::instance();
    return system ? system->mArbiter : nullptr;
}

ListenerMgr* SystemAccessor::getListenerMgr() {
    System* system = System::instance();
    return system ? system->mListenerMgr : nullptr;
}

AttenuationMgr* SystemAccessor::getAttenuationMgr() {
    System* system = System::instance();
    return system ? system->mAttenuationMgr : nullptr;
}

ShapeMgr* SystemAccessor::getShapeMgr() {
    System* system = System::instance();
    return system ? system->mShapeMgr : nullptr;
}

SpeakerBalanceUnifierMgr* SystemAccessor::getSpeakerBalanceUnifierMgr() {
    System* system = System::instance();
    return system ? system->mSpeakerBalanceUnifierMgr : nullptr;
}

SoundSourceUnifier* SystemAccessor::getSoundSourceUnifier() {
    System* system = System::instance();
    return system ? system->mSoundSourceUnifier : nullptr;
}

FinalFxMgr* SystemAccessor::getFinalFxMgr() {
    System* system = System::instance();
    return system ? system->mFinalFxMgr : nullptr;
}

}  // namespace aal
