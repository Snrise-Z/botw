#include "Game/Actor/Action/actionGiantHandClapToTarget.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

GiantHandClapToTarget::GiantHandClapToTarget(const InitArg& arg) : PunchAttack(arg) {}

GiantHandClapToTarget::~GiantHandClapToTarget() = default;

bool GiantHandClapToTarget::init_(sead::Heap* heap) {
    return PunchAttack::init_(heap);
}

void GiantHandClapToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkBodyName1_s.cstr()))
        body->setScale(1.5f);

    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkBodyName2_s.cstr()))
        body->setScale(1.5f);

    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkBodyName3_s.cstr()))
        body->setScale(1.5f);

    PunchAttack::enter_(params);
}

void GiantHandClapToTarget::leave_() {
    uking::ai::clearBoneControlLookAt(mActor);
    PunchAttack::leave_();

    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkBodyName1_s.cstr()))
        body->setScale(1.0f);

    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkBodyName2_s.cstr()))
        body->setScale(1.0f);

    if (auto* body =
            mActor->findPhysicsBodyByName(uking::act::getStr_Atk().cstr(), mAtkBodyName3_s.cstr()))
        body->setScale(1.0f);
}

void GiantHandClapToTarget::loadParams_() {
    PunchAttack::loadParams_();
    getStaticParam(&mAtkBodyScale_s, "AtkBodyScale");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GiantHandClapToTarget::calc_() {
    PunchAttack::calc_();
    uking::ai::setBoneControlLookAtPosWithOffset(mActor, *mTargetPos_d);
}

}  // namespace uking::action
