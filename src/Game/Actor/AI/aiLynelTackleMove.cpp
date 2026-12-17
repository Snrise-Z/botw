#include "Game/Actor/AI/aiLynelTackleMove.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

LynelTackleMove::LynelTackleMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelTackleMove::~LynelTackleMove() = default;

bool LynelTackleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LynelTackleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(5.0f);
    enablePlayerAndRagdollContact();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("近づき", &pack);  // Approach
}

void LynelTackleMove::leave_() {
    disablePlayerAndRagdollContact();
}

bool LynelTackleMove::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool LynelTackleMove::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (isCurrentChild("通り過ぎ"))  // Pass by
        return getCurrentChild()->isFinished();
    return false;
}

bool LynelTackleMove::isChangeable() const {
    return false;
}

bool LynelTackleMove::handleMessage_(const ksys::Message& message) {
    // 0x03000003 and 0x03000004 turn the player and ragdoll collision off and on again.
    if (message.getType().value == 0x03000003)
        disablePlayerAndRagdollContact();
    else if (message.getType().value == 0x03000004)
        enablePlayerAndRagdollContact();

    return false;
}

// NON_MATCHING: pure codegen difference; the control flow, the calls and the values are
// identical. The compiler keeps the normalized direction and front-direction vectors in different
// floating-point registers and interleaves their loads in a different order, and it encodes the
// timer's expiry check with a different floating-point condition code (semantically equal except
// for NaN).
void LynelTackleMove::calc_() {
    if (mTimer.value > sead::Mathf::epsilon())
        mTimer.update();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        if (isCurrentChild("近づき"))  // Approach
            changeToPassByChild();
        else
            setFinished();
        return;
    }

    if (child->isChangeable()) {
        if (isCurrentChild("近づき")) {
            sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
            dir.y = 0.0f;
            const f32 dist = dir.normalize();

            // Once the target is close enough, run past it.
            if (dist <= *mCloseEndDist_s) {
                changeToPassByChild();
                return;
            }

            const sead::Matrix34f& mtx = mActor->getMtx();
            sead::Vector3f front_dir = mtx.getBase(2);
            front_dir.y = 0.0f;
            front_dir.normalize();

            // The target is no longer in front of the actor either, so run past it.
            if (front_dir.dot(dir) < sead::Mathf::cos(*mCloseEndAngle_s)) {
                changeToPassByChild();
                return;
            }
        }

        if (mTimer.value <= sead::Mathf::epsilon()) {
            sead::Vector3f front_dir;
            uking::action::getActorFrontOnGravityPlane(&front_dir, mActor);

            // The actor has to be able to keep moving forwards for another few meters.
            const f32 dist = mActor->getVelocity().dot(front_dir) + 3.5f;
            if (uking::act::checkNavMeshLineOfSightAlongDir(dist, mActor, front_dir, nullptr, 1,
                                                            nullptr)) {
                setFailed();
                return;
            }
        }
    }

    if (!isCurrentChild("近づき"))  // Approach
        return;

    getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
}

// NON_MATCHING: pure codegen difference. The front direction and the position to run through are
// computed from the same values with the same operations; the compiler only assigns the
// floating-point operands to different registers and interleaves the loads differently.
void LynelTackleMove::changeToPassByChild() {
    const sead::Matrix34f& mtx = mActor->getMtx();
    sead::Vector3f front_dir = mtx.getBase(2);
    front_dir.normalize();

    // Run through the target's position and a bit further.
    const sead::Vector3f actor_pos = mtx.getTranslation();
    const sead::Vector3f pos =
        actor_pos + front_dir * (front_dir.dot(*mTargetPos_d - actor_pos) + *mThroughDist_s);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("通り過ぎ", &pack);  // Pass by
}

void LynelTackleMove::enablePlayerAndRagdollContact() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        cc->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    }

    auto* body_set = mActor->getRigidBodyByName(uking::act::getStr_Body().cstr());
    if (!body_set)
        return;

    auto& bodies = body_set->getRigidBodies();
    const s32 num_bodies = bodies.size();
    for (s32 i = 0; i < num_bodies; ++i) {
        auto* body = bodies[i];
        if (!body)
            continue;

        body->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        body->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    }
}

void LynelTackleMove::disablePlayerAndRagdollContact() {
    if (auto* cc = mActor->getCharacterController()) {
        cc->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        cc->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    }

    auto* body_set = mActor->getRigidBodyByName(uking::act::getStr_Body().cstr());
    if (!body_set)
        return;

    auto& bodies = body_set->getRigidBodies();
    const s32 num_bodies = bodies.size();
    for (s32 i = 0; i < num_bodies; ++i) {
        auto* body = bodies[i];
        if (!body)
            continue;

        body->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
        body->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    }
}

void LynelTackleMove::loadParams_() {
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getStaticParam(&mCloseEndAngle_s, "CloseEndAngle");
    getStaticParam(&mCloseEndDist_s, "CloseEndDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
