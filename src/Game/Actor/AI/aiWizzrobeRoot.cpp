#include "Game/Actor/AI/aiWizzrobeRoot.h"

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

WizzrobeRoot::WizzrobeRoot(const InitArg& arg)
    : EnemyRoot(arg), mWizzrobeMagicWeatherUnit(mActor) {}

WizzrobeRoot::~WizzrobeRoot() {
    auto** slot = static_cast<uking::WizzrobeMagicWeatherUnit**>(mWizzrobeMagicWeatherUnit_a);
    if (slot && *slot == &mWizzrobeMagicWeatherUnit)
        *slot = nullptr;
}

bool WizzrobeRoot::init_(sead::Heap* heap) {
    if (!EnemyRoot::init_(heap))
        return false;

    mWizzrobeMagicWeatherUnit.init(mStartASName_s, mStopASName_s, *mMagicTargetIdx_s);
    *static_cast<uking::WizzrobeMagicWeatherUnit**>(mWizzrobeMagicWeatherUnit_a) =
        &mWizzrobeMagicWeatherUnit;
    return true;
}

void WizzrobeRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);
}

void WizzrobeRoot::calc_() {
    EnemyRoot::calc_();
    mWizzrobeMagicWeatherUnit.update();
}

void WizzrobeRoot::changeToReaction() {
    if (auto* controller = getActor()->getCharacterController()) {
        sead::Vector3f dir;
        getActor()->getMtx().getBase(dir, 2);
        dir.normalize();

        controller->setRequestedVelocity(dir);
        controller->setSpeed(0.0f);
        controller->setVelocity(sead::Vector3f::zero);
    }

    EnemyRoot::changeToReaction();
}

void WizzrobeRoot::leave_() {
    EnemyRoot::leave_();
    if (mWizzrobeMagicWeatherUnit.mIsRequestActive)
        mWizzrobeMagicWeatherUnit.stop();
}

void WizzrobeRoot::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mMagicTargetIdx_s, "MagicTargetIdx");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mStopASName_s, "StopASName");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

}  // namespace uking::ai
