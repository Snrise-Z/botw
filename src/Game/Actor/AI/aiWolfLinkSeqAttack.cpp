#include "Game/Actor/AI/aiWolfLinkSeqAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {

/// Interpolates between @a min_angle and @a max_angle by @a ratio, subtracting a full turn when
/// the two angles cross the 0/2*pi boundary.
f32 interpolateAngle(f32 min_angle, f32 max_angle, f32 ratio) {
    const f32 two_pi = sead::Mathf::pi2();
    f32 angle;
    if (ratio >= 0.0f) {
        if (max_angle < min_angle) {
            angle = min_angle + ratio * ((max_angle + two_pi) - min_angle);
            if (angle >= two_pi)
                angle -= two_pi;
        } else {
            angle = min_angle + ratio * (max_angle - min_angle);
        }
    } else if (max_angle <= min_angle) {
        angle = min_angle - ratio * (max_angle - min_angle);
    } else {
        angle = (min_angle + two_pi) - ratio * (max_angle - (min_angle + two_pi));
        if (angle >= two_pi)
            angle -= two_pi;
    }
    return angle;
}

}  // namespace

WolfLinkSeqAttack::WolfLinkSeqAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkSeqAttack::~WolfLinkSeqAttack() = default;

bool WolfLinkSeqAttack::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(mActor);
    return mWolfLink != nullptr;
}

// NON_MATCHING: codegen only. Our build places the accessor at the top of the stack frame and
// addresses it relative to the frame pointer instead of the stack pointer, which costs one extra
// address computation. The control flow and the values that are read and written are identical.
void WolfLinkSeqAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mAttackHit = false;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mWolfLink->getTargetInfo().mTargetLink, &accessor)) {
        setFailed();
        return;
    }

    auto* navmesh = mActor->getNavMeshCharacter();
    auto* target = accessor.getNavMeshCharacter();
    if (!navmesh) {
        setFailed();
        return;
    }

    if (target) {
        navmesh->setTarget(target);
        mHasNavMeshTarget = true;
    } else {
        mHasNavMeshTarget = false;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mWolfLink->getTargetInfo().mPosition, "TargetPos", -1);
    changeChild("攻撃前", &pack);
}

// NON_MATCHING: codegen only. Our build uses a stack frame that is 0x10 bytes larger and one more
// callee-saved floating-point register, merges a few adjacent loads and stores, and shares the
// lower bound of the chain-attack charge clamp where the original duplicates it in both branches.
// The control flow and the values that are computed and stored are identical.
void WolfLinkSeqAttack::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* navmesh = mActor->getNavMeshCharacter();
    if (!navmesh || navmesh->getState() == 3) {
        mWolfLink->addRestrictedTarget(&mWolfLink->getTargetInfo().mTargetLink, 3);
        setFailed();
        return;
    }

    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("攻撃前")) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(mWolfLink->getTargetInfo().mPosition, "TargetPos", -1);
            changeChild("距離を縮める", &params);
            return;
        }

        if (isCurrentChild("距離を縮める") || !mWolfLink->getTargetInfo().mTargetLink.hasProc()) {
            setFailed();
            return;
        }

        if (isCurrentChild("攻撃")) {
            if (!*mPlayOnMissAI_s || mAttackHit) {
                setFinished();
                return;
            }

            if (!isCurrentChild("ミス"))
                changeChild("ミス", nullptr);
            return;
        }

        if (isCurrentChild("崖である")) {
            ksys::act::ai::InlineParamPack params;
            params.addVec3(mWolfLink->getTargetInfo().mPosition, "TargetPos", -1);
            changeChild("距離を縮める", &params);
            return;
        }

        if (isCurrentChild("ミス")) {
            setFailed();
            return;
        }
    }

    if (isCurrentChild("崖である"))
        return;

    if (isCurrentChild("距離を縮める")) {
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const sead::Vector3f forward = mActor->getMtx().getBase(2);

        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&mWolfLink->getTargetInfo().mTargetLink, &accessor)) {
            setFailed();
            return;
        }

        const sead::Matrix34f& mtx = accessor.getActorMtx();
        const sead::Vector3f target_pos = mtx.getTranslation();

        sead::Vector3f aabb_a;
        sead::Vector3f aabb_b;
        ksys::act::acc::getAabb(accessor, &aabb_a, &aabb_b);

        getCurrentChild()->setDynamicParam(target_pos, "TargetPos");

        sead::Vector3f surface;
        uking::act::calcEllipsoidPointTowardsPos(&surface, mtx, sead::BoundBox3f(aabb_a, aabb_b),
                                                 actor_pos);

        const f32 dist = sead::Mathf::sqrt(sead::Mathf::square(actor_pos.x - surface.x) +
                                           sead::Mathf::square(actor_pos.z - surface.z));
        if (dist <= *mDistBeginAttackAnimation_s) {
            const f32 ratio = 1.0f - dist / *mDistBeginAttackAnimation_s;
            f32 angle = interpolateAngle(*mAngleReqBeginAttackAnimationMin_s,
                                         *mAngleReqBeginAttackAnimationMax_s, ratio);
            angle = sead::Mathf::clamp(angle, *mAngleReqBeginAttackAnimationMin_s,
                                       *mAngleReqBeginAttackAnimationMax_s);

            sead::Vector3f dir(target_pos.x - actor_pos.x, 0.0f, target_pos.z - actor_pos.z);
            dir.normalize();

            if (forward.dot(dir) >= sead::Mathf::cos(angle)) {
                if (!isCurrentChild("攻撃"))
                    changeChild("攻撃", nullptr);
            }
        } else {
            mWolfLink->getNavMeshCharacter()->setGoalPos(target_pos);
        }
    }

    if (!isCurrentChild("攻撃"))
        return;
    if (mAttackHit)
        return;
    if (!uking::act::hasAttackInfo(mWolfLink))
        return;

    mAttackHit = true;
    if (!*mChargeChainAttackOnHit_s)
        return;

    mWolfLink->chargeChainAttack();
}

void WolfLinkSeqAttack::leave_() {
    auto* navmesh = mActor->getNavMeshCharacter();
    if (navmesh)
        navmesh->clearTargets();
    else
        setFailed();
}

void WolfLinkSeqAttack::loadParams_() {
    getStaticParam(&mDistBeginAttackAnimation_s, "DistBeginAttackAnimation");
    getStaticParam(&mAngleReqBeginAttackAnimationMin_s, "AngleReqBeginAttackAnimationMin");
    getStaticParam(&mAngleReqBeginAttackAnimationMax_s, "AngleReqBeginAttackAnimationMax");
    getStaticParam(&mPlayOnMissAI_s, "PlayOnMissAI");
    getStaticParam(&mChargeChainAttackOnHit_s, "ChargeChainAttackOnHit");
}

}  // namespace uking::ai
