#include "KingSystem/Sound/sndTestOfStrengthBgmGroup.h"

#include "KingSystem/Sound/sndBgmMgr.h"
#include "KingSystem/Sound/sndSound.h"

namespace ksys::snd {

void TestOfStrengthBgmGroup::init(sead::Heap* heap) {
    mMembers.allocBuffer(3, heap);
    mMembers.setOnAdd(&mOnAdd);
    mMembers.acquire(BgmType::cDungeonReward, heap);
    mMembers.acquire(BgmType::cDungeonNormal, heap);
    mMembers.acquire(BgmType::cDungeonBattle, heap);
}

void TestOfStrengthBgmGroup::calc() {
    if (mStarted)
        mMembers.calc();
}

void TestOfStrengthBgmGroup::start(f32 fade_sec) {
    mCanSelectBgm = false;
    if (!mStarted) {
        mMembers.start(fade_sec);
        mStarted = true;
    }
}

void TestOfStrengthBgmGroup::stop(f32 fade_sec) {
    if (mStarted) {
        mMembers.stop(fade_sec);
        mStarted = false;
    }
}

void TestOfStrengthBgmGroup::setUseRewardBgm(bool use_reward) {
    if (!mCanSelectBgm)
        return;

    mUseRewardBgm = use_reward;
    if (use_reward)
        mMembers.release(BgmType::cDungeonNormal);
    else
        mMembers.release(BgmType::cDungeonReward);
}

TestOfStrengthBgmGroup* getTestOfStrengthBgmGroup() {
    auto* sound = SoundMgr::instance();
    BgmGroup* group = nullptr;
    if (sound && sound->mBgmMgr)
        group = sound->mBgmMgr->getCurrentGroup();
    return sead::DynamicCast<TestOfStrengthBgmGroup>(group);
}

}  // namespace ksys::snd
