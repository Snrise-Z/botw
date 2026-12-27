#include "Game/Actor/AI/aiAirOctaWait.h"

#include "KingSystem/ActorSystem/AS/ASEvent.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

AirOctaWait::AirOctaWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AirOctaWait::~AirOctaWait() = default;

bool AirOctaWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AirOctaWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    changeChild("通常", nullptr);
}

// NON_MATCHING: the compiler selects the upper yaw bound instead of branching and spills fewer
// matrix intermediates. The two velocity reads still straddle the rotation change.
void AirOctaWait::rotateBodyYawTowardNegatedDir(const sead::Vector3f& dir) {
    auto* body = mActor->getMainBody();
    if (!body)
        return;

    auto front = mActor->getMtx().getBase(2);
    front.normalize();
    front.y = 0.0f;
    front.normalize();
    auto target = dir;
    target.y = 0.0f;
    target = -target;
    target.normalize();

    const f32 limit = ksys::VFR::instance()->getDeltaFrame() * sead::Mathf::deg2rad(5.0f);
    sead::Vector3f rotation;
    ksys::util::calcRotationVector(&rotation, front, target, sead::Vector3f::ey);
    rotation.y = sead::Mathf::clamp(rotation.y, -limit, limit);

    auto velocity = body->getAngularVelocity();
    const auto mtx = body->getTransform();
    sead::Matrix34f yaw, result;
    yaw.makeR({0.0f, rotation.y, 0.0f});
    result.setMul(mtx, yaw);
    body->changeRotation(result);
    velocity.y = body->getAngularVelocity().y;
    body->setAngularVelocity(velocity);
}

// NON_MATCHING: the original stores mCanStandby separately on each match. The compiler saves
// another register pair and shares one store between the two string comparisons.
void AirOctaWait::handleStandbyASEvent() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    ksys::as::ASEvent event;
    if (!as_list->invokeSequenceCallback(0x39, &event, 0, 0, &ksys::as::getASEventForFirstSlot, 0,
                                         true))
        return;
    if (event.mName == "待機可")
        mCanStandby = true;
    else if (event.mName == "待機不可")
        mCanStandby = false;
}

void AirOctaWait::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AirOctaWait::loadParams_() {
    getDynamicParam(&mIsSameChange_d, "IsSameChange");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

}  // namespace uking::ai
