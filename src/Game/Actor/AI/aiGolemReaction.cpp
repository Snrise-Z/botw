#include "Game/Actor/AI/aiGolemReaction.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

GolemReaction::GolemReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GolemReaction::~GolemReaction() = default;

bool GolemReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GolemReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

// NON_MATCHING: Clang reverses the operands of the pointer equality comparison.
bool GolemReaction::RigidBodyFilter::invoke(ksys::phys::RigidBody*,
                                            ksys::phys::RigidBody* candidate) {
    return mAttack.mAttackerBody == candidate;
}

// NON_MATCHING: The nested filter's vtable address is loaded through the GOT rather than
// formed directly. Both lookups use the same stack filter and stop on the first match.
void GolemReaction::findHitPartFromSensorAttack(bool* hit_right_arm, bool* hit_left_arm) {
    if (!hit_right_arm || !hit_left_arm)
        return;

    auto* actor = mActor;
    const s32 count = uking::act::getNumSensorAttackInfo(actor);
    for (s32 i = 0; i < count; ++i) {
        const auto* attack = uking::act::getSensorAttackInfo(actor, i);
        if (!attack || !(attack->mAttackType & 0x10))
            continue;

        RigidBodyFilter filter(*attack);
        auto* right = mActor->findPhysicsBodyByName(ksys::act::getStr_Tgt().cstr(),
                                                    mRightArmTgtBodyName_s.cstr());
        if (right && ksys::phys::findCollidingBody(right, nullptr, &filter)) {
            *hit_right_arm = true;
            return;
        }
        auto* left = mActor->findPhysicsBodyByName(ksys::act::getStr_Tgt().cstr(),
                                                   mLeftArmTgtBodyName_s.cstr());
        if (left && ksys::phys::findCollidingBody(left, nullptr, &filter)) {
            *hit_left_arm = true;
            return;
        }
    }
}

void GolemReaction::leave_() {
    uking::act::setGolemLegsMaxLinearVelocity(mActor, 200.0f);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsWigReaction);
}

void GolemReaction::loadParams_() {
    getStaticParam(&mClimbLimitTime_s, "ClimbLimitTime");
    getStaticParam(&mClampRestClimbTime_s, "ClampRestClimbTime");
    getStaticParam(&mIgnoreBombTime_s, "IgnoreBombTime");
    getStaticParam(&mRightArmTgtBodyName_s, "RightArmTgtBodyName");
    getStaticParam(&mLeftArmTgtBodyName_s, "LeftArmTgtBodyName");
    getStaticParam(&mBreakArmLXLinkKey_s, "BreakArmLXLinkKey");
    getStaticParam(&mBodyArmLName1_s, "BodyArmLName1");
    getStaticParam(&mBodyArmLName2_s, "BodyArmLName2");
    getStaticParam(&mChmArmLName_s, "ChmArmLName");
    getStaticParam(&mArmLMaterialName_s, "ArmLMaterialName");
    getStaticParam(&mBreakArmRXLinkKey_s, "BreakArmRXLinkKey");
    getStaticParam(&mBodyArmRName1_s, "BodyArmRName1");
    getStaticParam(&mBodyArmRName2_s, "BodyArmRName2");
    getStaticParam(&mChmArmRName_s, "ChmArmRName");
    getStaticParam(&mArmRMaterialName_s, "ArmRMaterialName");
    getAITreeVariable(&mGolemClimbedTime_a, "GolemClimbedTime");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

}  // namespace uking::ai
