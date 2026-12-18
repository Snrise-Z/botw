#include "Game/Actor/Action/actionChangePostureWithAS.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

ChangePostureWithAS::ChangePostureWithAS(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ChangePostureWithAS::~ChangePostureWithAS() = default;

bool ChangePostureWithAS::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ChangePostureWithAS::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    // The posture the actor is currently in. Standing is represented by an empty string.
    const sead::SafeString current = mActor->getASList()->getObjectName(59, true);
    if (current == "") {
        // Standing: pick the animation that leads to the requested posture.
        if (mPosture_d == "Crouch")
            playAS("Stand_To_Crouch", false, 0, 0, -1.0f);
        else if (mPosture_d == "SitOnObject")
            playAS("Stand_To_Sit", false, 0, 0, -1.0f);
        else if (mPosture_d == "Sit")
            playAS("Stand_To_Rest", false, 0, 0, -1.0f);
        else {
            setFailed();
            return;
        }
    } else if (current == "Crouch") {
        if (mPosture_d == "Stand")
            playAS("Crouch_To_Stand", false, 0, 0, -1.0f);
        else {
            setFailed();
            return;
        }
    } else if (current == "SitOnObject") {
        if (mPosture_d == "Stand")
            playAS("Sit_To_Stand", false, 0, 0, -1.0f);
        else {
            setFailed();
            return;
        }
    } else if (current == "Sit") {
        if (mPosture_d == "Stand")
            playAS("Rest_To_Stand", false, 0, 0, -1.0f);
        else {
            setFailed();
            return;
        }
    } else {
        setFailed();
        return;
    }

    // Standing is stored as an empty string in the AS object.
    mActor->getASList()->goLimpFromHeadShotMaybe(
        59, mPosture_d == "Stand" ? sead::SafeString("") : mPosture_d, 1);
}

void ChangePostureWithAS::leave_() {
    ksys::act::ai::Action::leave_();
}

void ChangePostureWithAS::loadParams_() {
    getDynamicParam(&mPosture_d, "Posture");
}

void ChangePostureWithAS::calc_() {
    uking::act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    uking::act::reduceAngularVelocityByRatio(getActor(), 0.0f);
    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
