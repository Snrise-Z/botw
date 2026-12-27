#include "Game/Actor/actLegIkPair.h"
#include "Game/Actor/actGiantEnemyLegsIk.h"
#include "Game/Actor/actPhysBoneChainLegIk.h"
#include "KingSystem/Physics/Rig/physBoneIkSolver.h"

namespace uking::act {

bool LegIkPairBase::initialize(sead::Heap* heap, const InitArg* arg, ksys::act::Actor* owner) {
    mOwner = owner;
    if (!mOwner || !init(heap, arg))
        return false;

    // Both accessors are called after successful initialization, even if their results are unused.
    getFirstFootIk();
    getSecondFootIk();
    return true;
}

void LegIkPairBase::reset() {
    if (auto* first = getFirstFootIk())
        first->resetState();
    if (auto* second = getSecondFootIk())
        second->resetState();
}

void LegIkPairBase::calc(const sead::Matrix34f&, bool, f32, ksys::phys::SystemGroupHandler*) {
    if (auto* first = getFirstFootIk())
        first->update();
    if (auto* second = getSecondFootIk())
        second->update();
}

GiantEnemyLegsIk::~GiantEnemyLegsIk() {
    for (s32 i = 0; i < 2; ++i)
        mFeet[i].finalize();
    if (mHeightIk) {
        ksys::phys::BoneIkSolver::destroy(mHeightIk);
        mHeightIk = nullptr;
    }
    if (mExtraIk) {
        delete mExtraIk;
        mExtraIk = nullptr;
    }
}

void GiantEnemyLegsIk::reset() {
    if (mHeightIk)
        mHeightIk->resetHeightOffset();
    LegIkPairBase::reset();
}

LegIkPair::~LegIkPair() {
    for (auto& foot : mFeet)
        foot.finalize();
}

LegIkBase* LegIkPair::getFirstFootIk() {
    return &mFeet[0];
}

LegIkBase* LegIkPair::getSecondFootIk() {
    return &mFeet[1];
}

}  // namespace uking::act
