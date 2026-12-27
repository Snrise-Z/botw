#include "Game/Actor/AI/behaviorSealNoticePlayerSound.h"

namespace uking::behavior {

SealNoticePlayerSound::SealNoticePlayerSound(const InitArg& arg) : Behavior(arg) {}

SealNoticePlayerSound::~SealNoticePlayerSound() = default;

bool SealNoticePlayerSound::init_(sead::Heap* heap) {
    return true;
}

void SealNoticePlayerSound::enter() {
    ++*mPlayerSoundSealRefCount;
}

void SealNoticePlayerSound::calc() {}

void SealNoticePlayerSound::leave() {
    --*mPlayerSoundSealRefCount;
}

void SealNoticePlayerSound::loadParams() {
    getAITreeVariable(&mPlayerSoundSealRefCount, "PlayerSoundSealRefCount");
}

}  // namespace uking::behavior
