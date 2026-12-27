#include "KingSystem/Sound/sndShrineBgmGroup.h"

namespace ksys::snd {

void ShrineBgmGroup::init(sead::Heap* heap) {
    mMembers.allocBuffer(2, heap);
    mMembers.setOnAdd(&mOnAdd);
    if (mUseRewardBgm)
        mMembers.acquire(BgmType::cDungeonReward, heap);
    else
        mMembers.acquire(BgmType::cDungeonNormal, heap);
    mMembers.acquire(BgmType::cDungeonBattle, heap);
}

void ShrineBgmGroup::calc() {
    if (mStarted)
        mMembers.calc();
}

void ShrineBgmGroup::start(f32 fade_sec) {
    if (!mStarted) {
        mMembers.start(fade_sec);
        mStarted = true;
    }
}

void ShrineBgmGroup::stop(f32 fade_sec) {
    if (mStarted) {
        mMembers.stop(fade_sec);
        mStarted = false;
    }
}

}  // namespace ksys::snd
