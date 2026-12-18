#include "Game/Actor/Action/actionInvisibleKorokWait.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

InvisibleKorokWait::InvisibleKorokWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

InvisibleKorokWait::~InvisibleKorokWait() = default;

bool InvisibleKorokWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void InvisibleKorokWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mStopTimer = 0;
}

void InvisibleKorokWait::leave_() {
    ksys::act::ai::Action::leave_();
}

void InvisibleKorokWait::loadParams_() {
    getStaticParam(&mSpeedDecreRate_s, "SpeedDecreRate");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
}

void InvisibleKorokWait::calc_() {
    if (auto* cc = mActor->getCharacterController())
        cc->setVelocity(sead::Vector3f::zero);

    if (mStopTimer >= *mDynStopTime_d) {
        mFlags.set(Flag::Changeable);
        setFinished();
        return;
    }

    mStopTimer += 1.0f;
}

}  // namespace uking::action
