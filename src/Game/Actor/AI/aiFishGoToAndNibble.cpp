#include "Game/Actor/AI/aiFishGoToAndNibble.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

FishGoToAndNibble::FishGoToAndNibble(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

FishGoToAndNibble::~FishGoToAndNibble() = default;

// NON_MATCHING: clang keeps the AABB components in floating point registers and reloads them
// pairwise, and picks the other operand for the commutative scale/size multiplications.
bool FishGoToAndNibble::init_(sead::Heap* heap) {
    mBody = getActor()->findPhysicsBodyByName("Body", "FoodMover");
    if (!mBody)
        return true;

    const sead::BoundBox3f& aabb = getActor()->getAabb();
    const sead::Vector3f& scale = getActor()->getScale();
    mSelfAabb = aabb;

    const sead::Vector3f& min = aabb.getMin();
    const sead::Vector3f& max = aabb.getMax();
    const sead::Vector3f center = (max + min) * 0.5f;
    const sead::Vector3f extent((scale.x * 0.5f) * (max.x - min.x),
                                (scale.y * 0.5f) * (max.y - min.y),
                                (scale.z * 0.5f) * (max.z - min.z));
    mSelfAabb.set(center - extent, center + extent);
    return true;
}

// NON_MATCHING: clang reloads the target AABB components as floating point pairs and reorders
// the commutative floating point operations compared to the original.
void FishGoToAndNibble::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(mTargetActor_d, &accessor)) {
        setFailed();
        return;
    }

    const sead::BoundBox3f& aabb = accessor.getAabb();
    mTargetAabb = aabb;

    const f32 half_x = (aabb.getMax().x - aabb.getMin().x) * 0.5f;
    const f32 half_y = (aabb.getMax().y - aabb.getMin().y) * 0.5f;
    const f32 half_z = (aabb.getMax().z - aabb.getMin().z) * 0.5f;
    mAdvanceDistance =
        mSelfAabb.getSizeZ() * 0.5f + sead::Mathf::max(sead::Mathf::max(half_x, half_y), half_z);

    sead::Vector3f pos = *mTargetPos_d;
    pos.y -= mTargetAabb.getSizeY() * 0.5f + mSelfAabb.getSizeY() * 0.5f;

    pack.addVec3(pos, "TargetPos", -1);
    changeChild("移動", &pack);

    mNibbleCount =
        sead::GlobalRandom::instance()->getU32(*mNumTimeNibbleRand_s) + *mNumTimeNibbleMin_s;
}

void FishGoToAndNibble::leave_() {
    if (mBody->isAddedToWorld() || mBody->isAddingBodyToWorld())
        mBody->removeFromWorld();
}

// NON_MATCHING: clang uses the equivalent ordered floating point branch variants, a different
// stack frame and register allocation, and tests the sign of the nibble counter differently.
void FishGoToAndNibble::calc_() {
    if (isFinished() || isFailed())
        return;

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (!child)
        return;

    if (!mTargetActor_d->hasProc()) {
        setFailed();
        return;
    }

    if (!getActor()->get68f().load() ||
        getActor()->get6f0() - mSelfAabb.getSizeY() * 0.5f <= *mDepthGiveUp_s) {
        child->setFinished();
        changeToMarchEndChild();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }
        if (isCurrentChild("移動")) {
            changeChild("待機", nullptr);
            return;
        }
        if (isCurrentChild("待機")) {
            changeToAdvanceChild();
            return;
        }
    }

    if (isCurrentChild("移動")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(mTargetActor_d, &accessor)) {
            setFailed();
            return;
        }

        sead::Vector3f target_pos;
        accessor.getActorMtx().getTranslation(target_pos);
        sead::Vector3f nibble_pos = target_pos;
        nibble_pos.y -= mTargetAabb.getSizeY() * 0.5f + mSelfAabb.getSizeY() * 0.5f;

        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = target_pos.x - actor_pos.x;
        const f32 dy = nibble_pos.y - actor_pos.y;
        const f32 dz = target_pos.z - actor_pos.z;
        const f32 dist2 = dx * dx + dy * dy + dz * dz;
        if (dist2 <= *mDistStartNibble_s * *mDistStartNibble_s) {
            changeChild("待機", nullptr);
        } else {
            child->getDynamicParamImpl<sead::Vector3f>(
                &nibble_pos, "TargetPos",
                &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                             ksys::AIDefParamType::Vec3>);
        }
    } else if (isCurrentChild("前進")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(mTargetActor_d, &accessor)) {
            setFailed();
            return;
        }

        sead::Vector3f advance_pos;
        accessor.getActorMtx().getTranslation(advance_pos);
        child->getDynamicParamImpl<sead::Vector3f>(
            &advance_pos, "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);

        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = advance_pos.x - actor_pos.x;
        const f32 dy = advance_pos.y - actor_pos.y;
        const f32 dz = advance_pos.z - actor_pos.z;
        const f32 dist2 = dx * dx + dy * dy + dz * dz;
        if (dist2 > mAdvanceDistance * mAdvanceDistance)
            return;

        ksys::act::ActorLinkConstDataAccess food;
        if (!ksys::act::acquireActor(mTargetActor_d, &food)) {
            setFailed();
            return;
        }

        sead::Vector3f pos;
        food.getActorMtx().getTranslation(pos);
        pos.y -= mTargetAabb.getSizeY() * 0.5f * 0.5f + mSelfAabb.getSizeY() * 0.5f * 0.5f;
        mBody->setPosition(pos, ksys::phys::PropagateToLinkedMotions{true});
        mBody->addToWorld();
        mTimer.value = 5.0f;
        mTimer.previous_value = 5.0f;

        if (mNibbleCount > 1) {
            mMarchStartPos = getActor()->getMtx().getTranslation();
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mMarchStartPos, "TargetPos", -1);
            changeChild("行進", &pack);
        } else {
            changeToMarchEndChild();
        }
    } else if (isCurrentChild("行進") || isCurrentChild("行進最後")) {
        if (mBody->isAddedToWorld()) {
            mTimer.update();
            if (mTimer.value <= sead::Mathf::epsilon())
                mBody->removeFromWorld();
        }

        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = mMarchStartPos.x - actor_pos.x;
        const f32 dy = mMarchStartPos.y - actor_pos.y;
        const f32 dz = mMarchStartPos.z - actor_pos.z;
        const f32 dist2 = dx * dx + dy * dy + dz * dz;
        if (dist2 < *mDistBackward_s * *mDistBackward_s)
            return;

        mNibbleCount -= 1;
        if (mNibbleCount > 0) {
            changeChild("待機", nullptr);
            return;
        }
        setFinished();
    }
}

void FishGoToAndNibble::changeToMarchEndChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(mTargetActor_d, &accessor)) {
        setFailed();
        return;
    }

    mMarchStartPos = getActor()->getMtx().getTranslation();

    sead::Vector3f pos;
    accessor.getActorMtx().getTranslation(pos);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("行進最後", &pack);
}

void FishGoToAndNibble::changeToAdvanceChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(mTargetActor_d, &accessor)) {
        setFailed();
        return;
    }

    sead::Vector3f pos;
    accessor.getActorMtx().getTranslation(pos);
    pos.y -= mTargetAabb.getSizeY() * 0.5f * 0.5f + mSelfAabb.getSizeY() * 0.5f * 0.5f;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("前進", &pack);
}

void FishGoToAndNibble::loadParams_() {
    getStaticParam(&mNumTimeNibbleMin_s, "NumTimeNibbleMin");
    getStaticParam(&mNumTimeNibbleRand_s, "NumTimeNibbleRand");
    getStaticParam(&mDistStartNibble_s, "DistStartNibble");
    getStaticParam(&mDistBackward_s, "DistBackward");
    getStaticParam(&mDepthGiveUp_s, "DepthGiveUp");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
