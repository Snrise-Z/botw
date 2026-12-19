#include "Game/Actor/Action/actionForkAerialAcrobatics.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

// NON_MATCHING: the instruction that adjusts the vtable pointer is scheduled one slot later;
// the stored value is the same.
ForkAerialAcrobatics::ForkAerialAcrobatics(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkAerialAcrobatics::~ForkAerialAcrobatics() = default;

bool ForkAerialAcrobatics::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAerialAcrobatics::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsRestoringGravity = false;

    if (auto* cc = mActor->getCharacterController())
        mInitialGravityFactor = cc->mGravityFactor;

    mFlags.set(Flag::Changeable);
}

void ForkAerialAcrobatics::leave_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setGravityFactor(mInitialGravityFactor);
}

void ForkAerialAcrobatics::loadParams_() {
    getStaticParam(&mSpeedKeepRatio_s, "SpeedKeepRatio");
    getStaticParam(&mRotSpeedKeepRatio_s, "RotSpeedKeepRatio");
    getStaticParam(&mMinGravityScale_s, "MinGravityScale");
    getStaticParam(&mGravityPer_s, "GravityPer");
    getStaticParam(&mRetGravityPer_s, "RetGravityPer");
    getStaticParam(&mIsStopGravitySpeed_s, "IsStopGravitySpeed");
}

// NON_MATCHING: the negated direction vector is materialised before the actor and the speed
// ratio are loaded in the first branch, and the ratio is reloaded in both branches instead of
// being shared; the computed values are identical.
void ForkAerialAcrobatics::calc_() {
    if (uking::ai::checkASHoldEventStart(mActor, 0x2f, nullptr, 0, 0))
        mIsRestoringGravity = true;

    if (mIsRestoringGravity) {
        uking::act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey, *mSpeedKeepRatio_s);
        mGravityFactor.lerp(mInitialGravityFactor, *mRetGravityPer_s);
    } else {
        if (*mIsStopGravitySpeed_s)
            uking::act::dampLinearVelocity(mActor, *mSpeedKeepRatio_s);
        else
            uking::act::dampHorizontalLinearVelocity(mActor, -sead::Vector3f::ey,
                                                     *mSpeedKeepRatio_s);
        mGravityFactor.lerp(*mMinGravityScale_s, *mGravityPer_s);
    }

    uking::act::reduceAngularVelocityByRatio(mActor, *mRotSpeedKeepRatio_s);
    mGravityFactor.updateStats();

    if (auto* cc = mActor->getCharacterController())
        cc->setGravityFactor(mGravityFactor.value);
}

}  // namespace uking::action
