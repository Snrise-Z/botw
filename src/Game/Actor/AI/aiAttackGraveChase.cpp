#include "Game/Actor/AI/aiAttackGraveChase.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

AttackGraveChase::AttackGraveChase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

AttackGraveChase::~AttackGraveChase() = default;

bool AttackGraveChase::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the compiler assigns the position temporary and the actor accessor of the change
// target to opposite stack slots compared to the original; the instructions and function size are
// identical, only the frame offsets differ.
void AttackGraveChase::enter_(ksys::act::ai::InlineParamPack* params) {
    sead::Vector3f target_pos;
    ksys::act::ai::InlineParamPack pack;

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(mTargetActor_d, &accessor);
        accessor.getActorMtx().getTranslation(target_pos);
    }

    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("行動", &pack);

    mTimer = 0;
    mIsNearTarget = false;
}

// NON_MATCHING: the compiler assigns the InlineParamPack and actor accessor temporaries different
// stack slots than the original; the instruction sequence and function size are identical, only
// the frame offsets differ.
void AttackGraveChase::calc_() {
    ksys::Timer::update(&mTimer, 1.0f);

    auto* child = getCurrentChild();
    if (child->isFinished()) {
        if (isCurrentChild("行動")) {
            mTimer = static_cast<f32>(*mActionTime_s - *mNearTime_s);

            sead::Vector3f target_pos;
            ksys::act::ai::InlineParamPack pack;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(mTargetActor_d, &accessor);
                accessor.getActorMtx().getTranslation(target_pos);
            }

            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("接近後", &pack);
        } else {
            setFinished();
        }
        return;
    }

    if (child->isFailed()) {
        setFailed();
        return;
    }

    if (child->isChangeable() && *mActionTime_s >= 1 && static_cast<s32>(mTimer) > *mActionTime_s) {
        setFinished();
        return;
    }

    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();

    const f32 dx = target_pos.x - actor_pos.x;
    const f32 dz = target_pos.z - actor_pos.z;
    const f32 distance = sead::Mathf::sqrt(dx * dx + dz * dz);

    if (distance < *mEndNear_s)
        mIsNearTarget = true;

    if (uking::act::isBgGroundHitFromAccess(accessor)) {
        mIsNearTarget = false;
    } else if (mIsNearTarget && target_pos.y - actor_pos.y > *mEndHeight_s) {
        setFailed();
        return;
    }

    sead::Vector3f parameter_pos;
    {
        ksys::act::ActorLinkConstDataAccess target_accessor;
        ksys::act::acquireActor(mTargetActor_d, &target_accessor);
        target_accessor.getActorMtx().getTranslation(parameter_pos);
    }

    getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
        &parameter_pos, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

void AttackGraveChase::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AttackGraveChase::loadParams_() {
    getStaticParam(&mActionTime_s, "ActionTime");
    getStaticParam(&mNearTime_s, "NearTime");
    getStaticParam(&mEndHeight_s, "EndHeight");
    getStaticParam(&mEndNear_s, "EndNear");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
