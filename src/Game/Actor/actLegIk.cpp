#include "Game/Actor/actGiantEnemyFootIk.h"
#include "Game/Actor/actGolemFootIk.h"
#include "Game/Actor/actGolemFootIkSolver.h"
#include "Game/Actor/actLegIkBase.h"
#include "Game/Actor/actLegIkPairWithExtraIk.h"
#include "Game/Actor/actPhysBoneChainLegIk.h"
#include "KingSystem/Physics/Rig/physBoneChain.h"
#include "KingSystem/Physics/Rig/physFootIk.h"
#include "KingSystem/Physics/Rig/physTwoBoneIk.h"

namespace uking::act {

bool LegIkBase::initWithOwner(sead::Heap* heap, const InitArg* arg, ksys::act::Actor* owner) {
    mOwner = owner;
    return mOwner && init(heap, arg);
}

bool LegIkBase::init(sead::Heap*, const InitArg*) {
    return true;
}

void LegIkBase::finalize() {}

void LegIkBase::reset() {}

void LegIkBase::calc() {}

void GiantEnemyFootIk::finalize() {
    if (mLegIk) {
        mLegIk->destroy();
        mLegIk = nullptr;
    }
    if (mFootIk) {
        ksys::phys::destroyFootIk(mFootIk);
        mFootIk = nullptr;
    }
}

void GiantEnemyFootIk::reset() {
    mHasGroundHit = false;
    mGroundPos.set(0.0f, 0.0f, 0.0f);
    mGroundNormal.set(0.0f, 0.0f, 0.0f);
    mSmoothedNormal = sead::Vector3f::ey;
    if (mLegIk)
        mLegIk->setWeight(0.0f);
}

const sead::SafeString& GiantEnemyFootIk::getBoneName() const {
    return mLegIk ? mLegIk->getTipBoneName() : sead::SafeString::cEmptyString;
}

GolemFootIk::GolemFootIk() = default;

GolemFootIk::~GolemFootIk() = default;

void GolemFootIk::finalize() {
    if (mSolver) {
        GolemFootIkSolver::destroy(mSolver);
        mSolver = nullptr;
    }
}

inline const sead::SafeString& GolemFootIkSolver::getTipBoneName() const {
    return mChain->getBoneName(mTip);
}

const sead::SafeString& GolemFootIk::getBoneName() const {
    return mSolver ? mSolver->getTipBoneName() : sead::SafeString::cEmptyString;
}

LegIkPairWithExtraIk::~LegIkPairWithExtraIk() {
    for (auto& foot : mFeet)
        foot.finalize();
    delete mExtraIk;
}

void LegIkPairWithExtraIk::reset() {
    LegIkPairBase::reset();
}

LegIkBase* LegIkPairWithExtraIk::getFirstFootIk() {
    return &mFeet[0];
}

LegIkBase* LegIkPairWithExtraIk::getSecondFootIk() {
    return &mFeet[1];
}

}  // namespace uking::act
