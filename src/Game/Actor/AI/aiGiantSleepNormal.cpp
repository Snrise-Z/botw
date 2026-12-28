#include "Game/Actor/AI/aiGiantSleepNormal.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

GiantSleepNormal::GiantSleepNormal(const InitArg& arg) : SleepNormal(arg) {}

GiantSleepNormal::~GiantSleepNormal() = default;

bool GiantSleepNormal::init_(sead::Heap* heap) {
    if (!SleepNormal::init_(heap))
        return false;
    mAwakeBody =
        mActor->findPhysicsBodyByName(ksys::act::getStr_Body().cstr(), mAwakeRbName_s.cstr());
    return true;
}

void GiantSleepNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    SleepNormal::enter_(params);
}

void GiantSleepNormal::leave_() {
    SleepNormal::leave_();
}

void GiantSleepNormal::loadParams_() {
    SleepNormal::loadParams_();
    getStaticParam(&mForceAwakeDist_s, "ForceAwakeDist");
    getStaticParam(&mAwakeRbName_s, "AwakeRbName");
}

void GiantSleepNormal::changeToWakeUp() {
    if (auto* awareness = mActor->getAwareness())
        awareness->enableSensor(0);
    changeChild("起き上がる", nullptr);
}

bool GiantSleepNormal::shouldWakeUp() {
    // Noticing a target uses the normal delay instead of waking the giant immediately.
    return mWakeReason >= WakeReason::PlayerContact && mWakeReason <= WakeReason::Damage;
}

void GiantSleepNormal::setNoticeTarget(s32 sensor, ksys::act::AwarenessSource* source) {
    mTargetPos = source->getLastPos();
    mWakeReason = WakeReason::Notice;
}

bool GiantSleepNormal::RigidBodyFilter::invoke(ksys::phys::RigidBody* body,
                                               ksys::phys::RigidBody* candidate) {
    return candidate->getContactLayer() == ksys::phys::ContactLayer::EntityPlayer;
}

}  // namespace uking::ai
