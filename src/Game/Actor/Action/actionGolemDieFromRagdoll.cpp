#include "Game/Actor/Action/actionGolemDieFromRagdoll.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadFormatPrint.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actDynamicActor.h"
#include "Game/Actor/actRagdollHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/Ragdoll/physRagdollInstance.h"
#include "KingSystem/Physics/Ragdoll/physRagdollRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

GolemDieFromRagdoll::GolemDieFromRagdoll(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GolemDieFromRagdoll::~GolemDieFromRagdoll() = default;

bool GolemDieFromRagdoll::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: only register allocation and instruction scheduling differ. This build keeps the
// actor and physics pointers in different callee-saved registers than the original and reuses the
// cached ragdoll instance for the bone loop where the original re-reads it from the actor; every
// call, condition and value that is stored is identical.
void GolemDieFromRagdoll::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    uking::act::disableAttClientsAndTgtBodyContact(actor);

    mTimer.reset(static_cast<f32>(*mTime_s));

    auto* instance = actor->getPhysics();
    if (!instance)
        return setFailed();
    auto* ragdoll = instance->getRagdollInstance();
    if (!ragdoll)
        return setFailed();

    auto* dynamic_actor = sead::DynamicCast<uking::act::DynamicActor>(actor);
    if (!dynamic_actor || !dynamic_actor->mRagdollHelper)
        return setFailed();
    auto* ragdoll_helper = dynamic_actor->mRagdollHelper;

    s32 blend_weight_state_idx = -1;
    if (!mRagdollControllerKey_s.isEmpty())
        blend_weight_state_idx = instance->findRagdollBlendWeightStateIdx(mRagdollControllerKey_s);
    if (blend_weight_state_idx < 0)
        blend_weight_state_idx = instance->getRagdollBlendWeightStateIdx();
    mBlendWeightStateIdx = blend_weight_state_idx;

    if (!uking::act::isRagdollAddedToWorld(actor) ||
        !uking::act::isFullRagdollActive(ragdoll_helper)) {
        uking::act::startFullRagdoll(ragdoll_helper);
    }

    instance->setRagdollBlendWeightState(mBlendWeightStateIdx);
    instance->setRagdollBlendWeightFactor(mBlendWeightStateIdx, -1.0f);

    ragdoll->setBonePoseWeight(-1, 0.0f);

    uking::act::setRagdollBoneContactByShapeVisibility(actor, mRagdollBodies[0]);
    uking::act::setRagdollBoneContactByShapeVisibility(actor, mRagdollBodies[1]);
    uking::act::setRagdollBoneContactByShapeVisibility(actor, mRagdollBodies[2]);
    uking::act::setRagdollBoneContactByShapeVisibility(actor, mRagdollBodies[3]);

    auto& ragdoll_bodies = ragdoll->getRigidBodies_();
    for (s32 i = 0; i < ragdoll_bodies.size(); ++i)
        ragdoll_bodies[i]->changeMotionType(ksys::phys::MotionType::Dynamic);

    uking::ai::setRagdollConstraintsEnabled(actor, false);

    if (auto* cc = actor->getCharacterController()) {
        cc->resetMovementState();
        cc->setSpeed(0.0f);
        cc->setMotionType(ksys::act::MotionType::Hover);
        cc->clearIgnoreImpulses(false);
    }

    mElapsedFrames = 0;

    if (!mXLinkKey_s.isEmpty()) {
        ksys::xlink::xlinkSearchAndEmit(actor, mXLinkKey_s.cstr(), ksys::xlink::SearchType::Both,
                                        nullptr);
    }
}

void GolemDieFromRagdoll::leave_() {
    ksys::act::ai::Action::leave_();
}

void GolemDieFromRagdoll::calc_() {
    if (mTimer.value <= sead::Mathf::epsilon()) {
        setFinished();
    } else {
        ++mElapsedFrames;
        mTimer.update();
    }

    syncCharacterControllerWithRagdollBone();

    if (mElapsedFrames == 2 && (*mBlownHeight_s > 0.0f || *mBlownSpeed_s > 0.0f))
        launchRagdollBoneAndEmitEffect();
    else
        limitRagdollBoneMotion();
}

// NON_MATCHING: only the stack layout differs. The original spills the character controller
// position to a separate stack slot before reading the bone position, while this build keeps both
// vectors in separate slots and their components in floating-point registers. The computed
// distance, the comparison and the calls are identical.
void GolemDieFromRagdoll::syncCharacterControllerWithRagdollBone() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    auto* ragdoll = mActor->getRagdollInstance();
    if (!ragdoll)
        return;

    auto* bone = ragdoll->getBoneRigidBodyByName(mPosBaseRagdollRbName_s);
    if (!bone)
        return;

    sead::Vector3f cc_pos;
    cc->getCurrentRigidBodyPosition(&cc_pos);

    sead::Vector3f bone_pos;
    bone->getPosition(&bone_pos);

    if ((bone_pos - cc_pos).length() > *mRagdollMoveLimitDist_s) {
        cc->setPosition(cc_pos);
        bone->setPosition(cc_pos, ksys::phys::PropagateToLinkedMotions{true});
        bone->setLinearVelocity(sead::Vector3f::zero);
    } else {
        cc->setPosition(bone_pos);
    }
}

// NON_MATCHING: only register allocation and stack layout differ. This build keeps the direction
// components in callee-saved registers and builds the velocity vector with a slightly larger
// frame. The launch speed, the direction scaling, the loop over the bones and the xlink call are
// identical.
void GolemDieFromRagdoll::launchRagdollBoneAndEmitEffect() {
    auto* ragdoll = mActor->getRagdollInstance();
    if (!ragdoll)
        return;

    auto* base_bone = ragdoll->getBoneRigidBodyByName(mPosBaseRagdollRbName_s);
    if (!base_bone)
        return;

    sead::Vector3f base_pos;
    base_bone->getPosition(&base_pos);

    const sead::Vector3f& gravity = ksys::phys::System::instance()->getGravity();
    const f32 jump_speed = uking::act::calcJumpSpeedForHeightMaybe(*mBlownHeight_s, &gravity);

    auto& ragdoll_bodies = ragdoll->getRigidBodies_();
    for (s32 i = 0; i < ragdoll_bodies.size(); ++i) {
        auto* bone = ragdoll_bodies[i];
        sead::Vector3f velocity{0.0f, jump_speed, 0.0f};
        if (bone != base_bone) {
            sead::Vector3f bone_pos;
            bone->getPosition(&bone_pos);

            sead::Vector3f dir = bone_pos - base_pos;
            dir.y = 0.0f;
            const f32 dist = dir.length();
            if (dist > 0.0f) {
                const f32 scale = (*mBlownSpeed_s * 30.0f) / dist;
                dir.x *= scale;
                dir.z *= scale;
            }
            velocity = dir;
            velocity.y = jump_speed;
        }
        bone->setLinearVelocity(velocity);
    }

    if (!mImpulseXLinkKey_s.isEmpty()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, mImpulseXLinkKey_s.cstr(),
                                        ksys::xlink::SearchType::Both, nullptr);
    }
}

// NON_MATCHING: the inline sead print formatter of this build reserves a different amount of
// scratch space, so the stack frame and the local offsets are 0x20 bytes smaller than in the
// original. The parameter names that are built, the loop bounds and every getStaticParam call are
// identical.
void GolemDieFromRagdoll::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mRagdollMoveLimitDist_s, "RagdollMoveLimitDist");
    getStaticParam(&mBlownHeight_s, "BlownHeight");
    getStaticParam(&mBlownSpeed_s, "BlownSpeed");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
    getStaticParam(&mRagdollControllerKey_s, "RagdollControllerKey");

    sead::FixedSafeString<64> name;
    for (s32 i = 0; i < 4; ++i) {
        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "RagdollBodyName%d", static_cast<u32>(i + 1);
            formatter.flush();
        }
        getStaticParam(&mRagdollBodies[i].mBoneName, name);
        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "MaterialName%d", static_cast<u32>(i + 1);
            formatter.flush();
        }
        getStaticParam(&mRagdollBodies[i].mMaterialName, name);
    }

    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getStaticParam(&mImpulseXLinkKey_s, "ImpulseXLinkKey");
}

}  // namespace uking::action
