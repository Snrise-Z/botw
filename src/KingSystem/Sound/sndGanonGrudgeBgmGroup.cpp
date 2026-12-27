#include "KingSystem/Sound/sndGanonGrudgeBgmGroup.h"

namespace ksys::snd {

void GanonGrudgeBgmGroup::init(sead::Heap* heap) {
    mMembers.allocBuffer(3, heap);
    mMembers.setOnAdd(&mOnAdd);

    BgmType type = BgmType::cEnv;
    switch (mRemains) {
    case Remains::Wind:
        type = BgmType::cRemainsNormalWind;
        break;
    case Remains::Fire:
        type = BgmType::cRemainsNormalFire;
        break;
    case Remains::Electric:
        type = BgmType::cRemainsNormalElec;
        break;
    case Remains::Water:
        type = BgmType::cRemainsNormalWater;
        break;
    }
    mMembers.acquire(type, heap);
    mMembers.acquire(BgmType::cGanonGrudgeBattle, heap);
}

void GanonGrudgeBgmGroup::calc() {
    if (mStarted)
        mMembers.calc();
}

void GanonGrudgeBgmGroup::start(f32 fade_sec) {
    if (!mStarted) {
        mMembers.start(fade_sec);
        mStarted = true;
    }
}

void GanonGrudgeBgmGroup::stop(f32 fade_sec) {
    if (mStarted) {
        mMembers.stop(fade_sec);
        mStarted = false;
    }
}

}  // namespace ksys::snd
