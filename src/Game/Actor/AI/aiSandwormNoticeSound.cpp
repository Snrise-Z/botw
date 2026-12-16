#include "Game/Actor/AI/aiSandwormNoticeSound.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

SandwormNoticeSound::SandwormNoticeSound(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SandwormNoticeSound::~SandwormNoticeSound() = default;

bool SandwormNoticeSound::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The copy of the dynamic TargetPos parameter into the
// cached noise position is emitted as three 4-byte component stores instead of an 8-byte and a
// 4-byte store; the same bytes are written either way.
void SandwormNoticeSound::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    mNoisePos = *mTargetPos_d;
    mActor->requestNoticeUIState(2, 0.0f);
    mTimer.reset(-1.0f, 0.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("振り向き", &pack);
}

void SandwormNoticeSound::leave_() {
    mNoticeLink.reset();
    mActor->requestNoticeUIState(0, 0.0f);

    if (uking::act::NoticedActorLinks* links = getEnemyOrNpcNoticedActorLinks(mActor))
        uking::act::removeNoticedActorLinkFlagsFromAll(links, 4);
}

void SandwormNoticeSound::changeToMoveChild() {
    mHasLockedOnPos = false;
    mHasLockedOnTarget = false;
    updateNoiseTargetLinkWhileMoving();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler computes the two matrix-vector products
// (the child's target position and the stored attack position) together, reusing the matrix
// loads, whereas the original computes them one after the other; every value is identical.
void SandwormNoticeSound::changeToAttackChild() {
    const sead::Matrix34f& mtx = mActor->getMtx();
    const sead::Vector3f target_pos = mtx * sead::Vector3f(0.0f, 0.0f, 0.1f);

    mAttackPos = mtx * sead::Vector3f(0.0f, 0.0f, 1.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    changeChild("攻撃", &pack);
}

void SandwormNoticeSound::changeToLostSightChild() {
    mActor->requestNoticeUIState(0, 0.0f);
    mNoticeLink.reset();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("見失い", &pack);
}

void SandwormNoticeSound::updateNoiseTargetLinkWhileMoving() {
    if (!isCurrentChild("移動") || mHasLockedOnTarget)
        return;

    const sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    if (!(ksys::util::sqXZDistance(actor_pos, target_pos) <=
          sead::Mathf::square(*mTargetActorLockOnDist_s)))
        return;

    mActor->requestNoticeUIState(4, 0.0f);
    mTimer.reset(15.0f, -1.0f);
    mHasLockedOnPos = false;
    mHasLockedOnTarget = true;
    mNearestNoisePos = *mTargetPos_d;
    mNoticeLink = *mTargetActor_d;
}

// NON_MATCHING: pure codegen difference. The compiler schedules the loads and stores of the
// cached/target distance computations, the AutoPlacementMgr singleton null check and the actor
// matrix translation extraction differently; every value and branch is identical.
void SandwormNoticeSound::calc_() {
    if (!(mTimer.value <= sead::Mathf::epsilon())) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon())
            mActor->requestNoticeUIState(0, 0.0f);
    }

    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("振り向き")) {
            changeToMoveChild();
            return;
        }

        if (isCurrentChild("移動")) {
            if (child->isFinished()) {
                changeToAttackChild();
                return;
            }
            setFailed();
            return;
        }

        if (isCurrentChild("攻撃")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mAttackPos, "TargetPos", -1);
            changeChild("攻撃後始末", &pack);
            return;
        }

        if (isCurrentChild("攻撃後始末")) {
            auto* link = getEnemyTargetLink(mActor);
            if (!link || !link->hasProc()) {
                setFailed();
                return;
            }

            ksys::act::ActorLinkConstDataAccess accessor;
            if (!ksys::act::acquireActor(link, &accessor)) {
                setFinished();
                return;
            }

            const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
            if (AutoPlacementMgr::instance() != nullptr &&
                AutoPlacementMgr::instance()->isNonAutoPlacement(pos, true)) {
                resetEnemyTarget(mActor);
                setFailed();
            } else {
                setFinished();
            }
            return;
        }

        setFailed();
        return;
    }

    if (isCurrentChild("移動") && mHasLockedOnTarget) {
        if (mNoticeLink != *mTargetActor_d)
            return;

        if (!(AutoPlacementMgr::instance() != nullptr &&
              AutoPlacementMgr::instance()->isNonAutoPlacement(*mTargetPos_d, true))) {
            auto* navmesh = mActor->getNavMeshCharacter();
            if (navmesh != nullptr) {
                sead::Vector3f hit_pos;
                if (navmesh->queryNearestPosition(&hit_pos, *mTargetPos_d, 0.5f).isValid()) {
                    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
                    if (!(ksys::util::sqXZDistance(actor_pos, mNearestNoisePos) >
                          ksys::util::sqXZDistance(actor_pos, *mTargetPos_d))) {
                        if (!mHasLockedOnPos) {
                            mNearestNoisePos = *mTargetPos_d;
                            if (sead::Mathf::sqrt(ksys::util::sqXZDistance(
                                    actor_pos, *mTargetPos_d)) < *mTargetPosLockOnDist_s)
                                mHasLockedOnPos = true;
                        }
                    } else {
                        mNearestNoisePos = *mTargetPos_d;
                    }
                    child->setDynamicParam(mNearestNoisePos, "TargetPos");
                    return;
                }
            }
        }

        changeToLostSightChild();
        return;
    }

    if (!isCurrentChild("攻撃") && !isCurrentChild("攻撃後始末")) {
        updateNoiseTargetLinkWhileMoving();

        if (!(AutoPlacementMgr::instance() != nullptr &&
              AutoPlacementMgr::instance()->isNonAutoPlacement(*mTargetPos_d, true))) {
            auto* navmesh = mActor->getNavMeshCharacter();
            if (navmesh != nullptr) {
                sead::Vector3f hit_pos;
                if (navmesh->queryNearestPosition(&hit_pos, *mTargetPos_d, 0.5f).isValid()) {
                    if (isCurrentChild("見失い")) {
                        changeToMoveChild();
                        return;
                    }
                    child->setDynamicParam(*mTargetPos_d, "TargetPos");
                    return;
                }
            }
        }

        if (!isCurrentChild("見失い"))
            changeToLostSightChild();
        return;
    }

    if (mNoticeLink == *mTargetActor_d && ksys::act::isPlayerProfile(&mNoticeLink)) {
        if (!(AutoPlacementMgr::instance() != nullptr &&
              AutoPlacementMgr::instance()->isNonAutoPlacement(*mTargetPos_d, true))) {
            auto* navmesh = mActor->getNavMeshCharacter();
            if (navmesh != nullptr) {
                sead::Vector3f hit_pos;
                if (navmesh->queryNearestPosition(&hit_pos, *mTargetPos_d, 0.5f).isValid()) {
                    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
                    if (sead::Mathf::sqrt(ksys::util::sqXZDistance(actor_pos, *mTargetPos_d)) >
                        *mRetryDist_s)
                        mAttackPos = *mTargetPos_d;
                }
            }
        }
    }

    if (isCurrentChild("攻撃後始末"))
        child->setDynamicParam(mAttackPos, "TargetPos");
}

void SandwormNoticeSound::loadParams_() {
    getStaticParam(&mRetryDist_s, "RetryDist");
    getStaticParam(&mTargetActorLockOnDist_s, "TargetActorLockOnDist");
    getStaticParam(&mTargetPosLockOnDist_s, "TargetPosLockOnDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
