#include "Game/Actor/AI/behaviorCurseGanonBGMApplyLPF.h"

#include "KingSystem/Sound/sndBgm.h"

namespace uking::behavior {

CurseGanonBGMApplyLPF::CurseGanonBGMApplyLPF(const InitArg& arg) : Behavior(arg) {}

CurseGanonBGMApplyLPF::~CurseGanonBGMApplyLPF() = default;

bool CurseGanonBGMApplyLPF::init_(sead::Heap*) {
    return true;
}

void CurseGanonBGMApplyLPF::enter() {
    mBgm = nullptr;
}

void CurseGanonBGMApplyLPF::calc() {
    if (mBgm)
        return;

    mBgm = ksys::snd::getCurseGanonBgm();
    if (mBgm)
        mBgm->setLowPassFilter(*mLPF);
}

void CurseGanonBGMApplyLPF::leave() {
    mBgm = nullptr;
}

void CurseGanonBGMApplyLPF::loadParams() {
    getF32(&mLPF, "LPF");
}

}  // namespace uking::behavior
