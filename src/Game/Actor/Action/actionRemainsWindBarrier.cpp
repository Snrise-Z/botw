#include "Game/Actor/Action/actionRemainsWindBarrier.h"

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Utils/SafeDelete.h"

namespace uking::action {

RemainsWindBarrier::RemainsWindBarrier(const InitArg& arg) : ksys::act::ai::Action(arg) {}

// NON_MATCHING: the compiler stores the base vtable and computes the ParamPack sub-object address
// with a separate add instead of a post-indexed store; the destructor logic is identical.
RemainsWindBarrier::~RemainsWindBarrier() {
    ksys::util::safeDelete(mModelBindInfo);
}

bool RemainsWindBarrier::init_(sead::Heap* heap) {
    mModelBindInfo = new (heap) ksys::act::ModelBindInfo();
    return true;
}

void RemainsWindBarrier::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    auto* physics = actor->getPhysics();

    if (auto* body_set = physics->findBodyGroupByName(uking::act::getStr_Atk())) {
        if (body_set->getRigidBodies().size() == 0) {
            mAtkBody = nullptr;
        } else {
            mAtkBody = body_set->getRigidBodies()[0];
            if (mAtkBody) {
                auto* sensor = uking::act::getActorAttackSensor(actor);
                const auto* attack = actor->getParam()->getRes().mGParamList->getAttack();
                sensor->setAttackParams(0.0f, 0x4000, 0xc, attack->mPower.ref(), 0, 0, 1, -1,
                                        false, 1, -1);
                mAtkBody->setTransform(actor->getMtx(),
                                       ksys::phys::PropagateToLinkedMotions(true));
                uking::act::resetAttackRigidBodyContactLayer(mAtkBody, actor, nullptr);
                uking::act::addAttackRigidBodyToWorld(mAtkBody, nullptr);
            }
        }
    }

    mLodBody = actor->getPhysics()->findBodyGroupByName(uking::act::getStr_Lod());
    if (mLodBody) {
        mLodBody->setTransform(actor->getMtx());
        mLodBody->addToWorld();
    }
}

void RemainsWindBarrier::leave_() {
    ksys::act::ai::Action::leave_();
}

void RemainsWindBarrier::loadParams_() {}

void RemainsWindBarrier::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
