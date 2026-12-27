#include "KingSystem/Sound/sndTutorialDungeonBgmGroup.h"

namespace ksys::snd {

void TutorialDungeonBgmGroup::init(sead::Heap* heap) {
    mMembers.allocBuffer(2, heap);
    mMembers.setOnAdd(&mOnAdd);
    mMembers.acquire(BgmType::cDungeonNormal, heap);
    mMembers.acquire(BgmType::cTutorialDungeonBattle, heap);
}

void TutorialDungeonBgmGroup::calc() {
    if (mStarted)
        mMembers.calc();
}

void TutorialDungeonBgmGroup::start(f32 fade_sec) {
    if (!mStarted) {
        mMembers.start(fade_sec);
        mStarted = true;
    }
}

void TutorialDungeonBgmGroup::stop(f32 fade_sec) {
    if (mStarted) {
        mMembers.stop(fade_sec);
        mStarted = false;
    }
}

}  // namespace ksys::snd
