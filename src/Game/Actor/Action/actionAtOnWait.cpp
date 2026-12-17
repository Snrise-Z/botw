#include "Game/Actor/Action/actionAtOnWait.h"

#include "Game/Actor/System/actAtkSensor.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"

namespace uking::action {

AtOnWait::AtOnWait(const InitArg& arg) : ksys::act::ai::Action(arg) {}

bool AtOnWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the body loop is rotated differently: the original tests the index against a
// hoisted last index and reloads the body count before the head test, while our build reloads the
// count at the loop latch and compares against it.
void AtOnWait::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* body_set = mActor->getRigidBodyByName(uking::act::getStr_Atk().cstr());
    if (body_set) {
        auto& mtx = mActor->getMtx();
        auto& bodies = body_set->getRigidBodies();
        for (s32 i = 0; i < bodies.size(); ++i) {
            auto* body = bodies[i];
            if (!body)
                continue;

            if (!body->isAddedToWorld())
                body->setTransform(mtx, ksys::phys::PropagateToLinkedMotions(true));

            // The AtkAttrType parameter selects the attack attribute bits reported by the sensor.
            u32 attack_attr;
            switch (*mAtkAttrType_s) {
            case 0:
                attack_attr = 0x9;
                break;
            case 1:
                attack_attr = 0xa;
                break;
            case 2:
                attack_attr = 0xc;
                break;
            case 3:
                attack_attr = 0x20000008;
                break;
            default:
                attack_attr = 0x9;
                break;
            }

            auto* sensor = uking::act::getActorAttackSensor(mActor);
            const auto* attack = mActor->getParam()->getRes().mGParamList->getAttack();
            sensor->setAttackParams(0.0f, 1, attack_attr, attack->mPower.ref(),
                                    attack->mImpulseLarge.ref(), attack->mGuardBreakPower.ref(), 0,
                                    -1, false, 1, -1);
            uking::act::addAttackRigidBodyToWorld(body, nullptr);
        }
    }

    mFlags.set(Flag::Changeable);
}

// NON_MATCHING: the loop exit test is arranged differently: the original compares the index
// against a hoisted last index, while our build compares it against the reloaded body count.
void AtOnWait::leave_() {
    auto* body_set = mActor->getRigidBodyByName(uking::act::getStr_Atk().cstr());
    if (!body_set)
        return;

    auto& bodies = body_set->getRigidBodies();
    for (s32 i = 0; i < bodies.size(); ++i) {
        if (auto* body = bodies[i])
            uking::act::removeAttackRigidBodyFromWorld(body);
    }
}

void AtOnWait::loadParams_() {
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
}

// NON_MATCHING: the loop exit test is arranged differently: the original compares the index
// against a hoisted last index, while our build compares it against the reloaded body count.
void AtOnWait::calc_() {
    auto* body_set = mActor->getRigidBodyByName(uking::act::getStr_Atk().cstr());
    if (!body_set)
        return;

    auto& mtx = mActor->getMtx();
    auto& bodies = body_set->getRigidBodies();
    for (s32 i = 0; i < bodies.size(); ++i) {
        if (auto* body = bodies[i])
            body->changePositionAndRotation(mtx);
    }
}

}  // namespace uking::action
