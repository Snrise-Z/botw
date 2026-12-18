#include "Game/Actor/Action/actionAirOctaMoveBase.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

AirOctaMoveBase::AirOctaMoveBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

AirOctaMoveBase::~AirOctaMoveBase() = default;

bool AirOctaMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void AirOctaMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void AirOctaMoveBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void AirOctaMoveBase::loadParams_() {
    getStaticParam(&mAmplitude_s, "Amplitude");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mGoalInSuccessEnd_s, "GoalInSuccessEnd");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

void AirOctaMoveBase::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the compiler negates the gravity vector before computing its length, keeps the
// vectors in different registers and assigns them to different stack slots than the original;
// the values computed and the functions called are identical.
void getActorFrontOnGravityPlane(sead::Vector3f* out, ksys::act::Actor* actor) {
    sead::Vector3f front = actor->getMtx().getBase(2);

    sead::Vector3f up_dir;
    uking::act::getActorGravity(&up_dir, actor);
    up_dir = -up_dir;
    if (up_dir.normalize() < sead::Mathf::epsilon())
        up_dir = sead::Vector3f::ey;

    ksys::util::projectOnPlane(&front, front, up_dir);
    front.normalize();
    *out = front;
}

}  // namespace uking::action
