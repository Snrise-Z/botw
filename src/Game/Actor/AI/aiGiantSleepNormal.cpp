#include "Game/Actor/AI/aiGiantSleepNormal.h"

#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

GiantSleepNormal::GiantSleepNormal(const InitArg& arg) : SleepNormal(arg) {}

GiantSleepNormal::~GiantSleepNormal() = default;

bool GiantSleepNormal::init_(sead::Heap* heap) {
    return SleepNormal::init_(heap);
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

bool GiantSleepNormal::RigidBodyFilter::invoke(ksys::phys::RigidBody* body,
                                               ksys::phys::RigidBody* candidate) {
    return candidate->getContactLayer() == ksys::phys::ContactLayer::EntityPlayer;
}

}  // namespace uking::ai
