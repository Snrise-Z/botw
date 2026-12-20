#include "Game/Actor/AI/aiWolfLinkChainAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiIsAliveEnemyOrWolfOrBearActorFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actTargetInfo.h"
#include "Game/Actor/actWolfLink.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

// NON_MATCHING: codegen only. The member initialisation stores are emitted in a different order
// and use different registers; the stored values and offsets are identical.
WolfLinkChainAttack::WolfLinkChainAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkChainAttack::~WolfLinkChainAttack() = default;

bool WolfLinkChainAttack::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(mActor);
    return mWolfLink != nullptr;
}

// NON_MATCHING: codegen only. The compiler hoists the load of the animal unit rate before the
// getRideableUnchecked call instead of leaving it after that call.
void WolfLinkChainAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mAttackCount = 0;
    for (u32& id : mAttackedTargetIds)
        id = ~0u;
    mAttackHit = false;

    if (*mIsInvincible_s)
        mWolfLink->startInvincible(false, false);

    // Choose the attack attribute from the target while the chain attack is active.
    mWolfLink->mFlags.setBit(9);

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    cc->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    mActor->getRideableUnchecked()->mAnimalUnitRate = *mAnimalUnitRate_s;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("攻撃前", &pack);
}

// NON_MATCHING: codegen only. The register allocation of the chain attack charge clamp differs;
// the computed value and the clamped range are identical.
void WolfLinkChainAttack::leave_() {
    if (*mIsInvincible_s)
        mWolfLink->endInvincible();

    mWolfLink->mFlags.resetBit(9);

    if (auto* cc = mActor->getCharacterController()) {
        cc->setContactNone();
        cc->setColImpulseScale(1.0f);
    }
    mActor->getRideableUnchecked()->mAnimalUnitRate = 1.0f;

    mWolfLink->mChainAttackCharge = sead::Mathf::clamp(
        mWolfLink->mChainAttackCharge + (-100.0f / *mNumAttacks_s) * mAttackCount, 0.0f, 100.0f);
}

// NON_MATCHING: codegen only. The lead position components are kept in different temporary
// registers and the intermediate position is spilled to the stack in a different order.
void WolfLinkChainAttack::changeToTurnToTargetChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mWolfLink->getTargetInfo().mTargetLink, &accessor))
        return;

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    const sead::Vector3f target_pos = mtx.getTranslation();
    const sead::Vector3f& velocity = ksys::act::acc::getVelocity(accessor);

    // Aim ahead of the moving target by the time it takes to play the turn and attack animations.
    const f32 lead = 20.0f / *mTurnAnimPlayRate_s + 7.0f / *mAttackAnimPlayRate_s;
    sead::Vector3f pos(target_pos.x + velocity.x * lead, target_pos.y + velocity.y * lead,
                       target_pos.z + velocity.z * lead);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("ターゲットを向く", &pack);
}

// NON_MATCHING: codegen only. The register allocation and the expression form of the best
// candidate comparison differ (branchless selects instead of branches), and one of the two
// identical id reads is shared; the candidates considered and the result are identical.
bool WolfLinkChainAttack::selectNextTarget() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    const s32 num_sources = awareness->getSourcePool().getNumSources();
    if (num_sources < 1)
        return false;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    uking::ai::IsAliveEnemyOrWolfOrBearActorFilter filter;

    ksys::act::AwarenessSource* best_source = nullptr;
    u32 best_id = -1;
    f32 best_distance = 0.0f;
    bool best_was_attacked = false;

    for (s32 i = 0; i < num_sources; ++i) {
        auto* source = awareness->getSourcePool().getNextSource(&filter);
        if (!source)
            break;

        ksys::act::ActorLinkConstDataAccess accessor;
        if (!ksys::act::acquireActor(&source->getTargetLink(), &accessor))
            continue;
        if (accessor.actorGetLife() < 1)
            continue;
        if (accessor.hasTag(0xc0bbd8ef))
            continue;

        const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
        const f32 distance = sead::Mathf::sqrt(ksys::util::sqXZDistance(actor_pos, target_pos));
        if (distance > *mAttackDistanceOffset_s * -0.5f + 20.0f)
            continue;

        const u32 target_id = accessor.getId();

        bool was_attacked = false;
        for (s32 j = 0; j < mAttackCount; ++j) {
            const s32 index = j < 10 ? j : 0;
            if (mAttackedTargetIds[index] == target_id) {
                was_attacked = true;
                break;
            }
        }

        bool accept = false;
        if (!best_source || best_id == mTargetId) {
            accept = true;
        } else if (target_id != mTargetId) {
            if (best_was_attacked) {
                accept = distance < best_distance || !was_attacked;
            } else {
                best_was_attacked = false;
                accept = !was_attacked && distance < best_distance;
            }
        }

        if (accept) {
            best_source = source;
            best_id = target_id;
            best_distance = distance;
            best_was_attacked = was_attacked;
        }
    }

    if (!best_source)
        return false;

    mTargetSource = best_source;
    mTargetId = best_id;
    mTargetDistance = best_distance;
    mTargetWasAttacked = best_was_attacked;
    setEnemyTarget(mActor, &best_source->getTargetLink(), nullptr, nullptr);
    return true;
}

// NON_MATCHING: codegen only. The register allocation and the addressing form used to read the
// source count differ; the iteration and the counted condition are identical.
s32 WolfLinkChainAttack::countAliveAwareTargets() {
    auto* awareness = mWolfLink->getAwareness();
    if (!awareness)
        return 0;

    const s32 num_sources = awareness->getSourcePool().getNumSources();
    if (num_sources < 1)
        return 0;

    uking::ai::IsAliveEnemyOrWolfOrBearActorFilter filter;

    s32 count = 0;
    for (s32 i = 0; i < num_sources; ++i) {
        auto* source = awareness->getSourcePool().getNextSource(&filter);
        if (!source)
            break;

        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&source->getTargetLink(), &accessor) &&
            accessor.actorGetLife() > 0) {
            ++count;
        }
    }
    return count;
}

// NON_MATCHING: codegen only. Register allocation and instruction scheduling differ: the wolf's
// forward vector components are loaded at a different point, some identical reloads are shared
// and the compiler merges blocks slightly differently. The calls, conditions and values are
// identical.
void WolfLinkChainAttack::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* as_list = mActor->getASList();
    if (!as_list) {
        setFailed();
        return;
    }

    if (isCurrentChild("ターゲットを向く")) {
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                        *mTurnAnimPlayRate_s);
    } else if (isCurrentChild("攻撃")) {
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                        *mAttackAnimPlayRate_s);
        if (auto* cc = mActor->getCharacterController())
            cc->setColImpulseScale(0.0f);
    } else if (as_list->getCurrentASName(0, 0) != "Howling") {
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                        *mBeginEndAnimASPlayRate_s);
    }

    as_list->setObjectValue(0x10, 0, 9999.0f);

    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("攻撃前")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("距離を縮む", &pack);
            return;
        }

        if (isCurrentChild("距離を縮む")) {
            changeToTurnToTargetChild();
            return;
        }

        if (isCurrentChild("ターゲットを向く")) {
            const sead::Matrix34f& mtx = mWolfLink->getMtx();
            const sead::Vector3f actor_pos = mtx.getTranslation();
            const sead::Vector3f target_pos = mWolfLink->getTargetInfo().mPosition;

            sead::Vector3f dir = target_pos - actor_pos;
            const f32 distance = dir.normalize();

            const f32 angle =
                sead::Mathf::clamp((distance / -20.0f) * 90.0f + 180.0f, 180.0f, 90.0f);
            const sead::Vector3f forward = mtx.getBase(2);
            if (forward.dot(dir) >= sead::Mathf::cos(sead::Mathf::deg2rad(angle))) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
                changeChild("攻撃", &pack);
                return;
            }

            changeToTurnToTargetChild();
            return;
        }

        if (isCurrentChild("攻撃")) {
            if (mAttackHit || *mIsIncrementHitOnMiss_s)
                ++mAttackCount;

            if (mAttackCount < *mNumAttacks_s && selectNextTarget()) {
                changeToTurnToTargetChild();
                return;
            }

            if (countAliveAwareTargets() > 0) {
                setFinished();
                return;
            }

            changeChild("攻撃後", nullptr);
            return;
        }

        if (isCurrentChild("攻撃後"))
            setFinished();
    }

    if (isCurrentChild("距離を縮む")) {
        if (getCurrentChild()->setDynamicParam(mWolfLink->getTargetInfo().mPosition, "TargetPos")) {
            const sead::Vector3f actor_pos = mWolfLink->getMtx().getTranslation();
            const sead::Vector3f target_pos = mWolfLink->getTargetInfo().mPosition;
            const f32 distance = sead::Mathf::sqrt(ksys::util::sqXZDistance(actor_pos, target_pos));
            if (distance + *mAttackDistanceOffset_s > 20.0f)
                return;
        }

        changeToTurnToTargetChild();
        return;
    }

    if (isCurrentChild("攻撃")) {
        if (!uking::act::hasAttackInfo(mWolfLink))
            return;

        // Remember the id of the target that this attack hit so that the following attacks
        // prefer targets that have not been attacked yet.
        if (static_cast<u32>(mAttackCount) < 10)
            mAttackedTargetIds[mAttackCount] = mTargetId;
        mAttackHit = true;
    }
}

void WolfLinkChainAttack::loadParams_() {
    getStaticParam(&mNumAttacks_s, "NumAttacks");
    getStaticParam(&mAnimalUnitRate_s, "AnimalUnitRate");
    getStaticParam(&mBeginEndAnimASPlayRate_s, "BeginEndAnimASPlayRate");
    getStaticParam(&mTurnAnimPlayRate_s, "TurnAnimPlayRate");
    getStaticParam(&mAttackAnimPlayRate_s, "AttackAnimPlayRate");
    getStaticParam(&mAttackAnimMinDistance_s, "AttackAnimMinDistance");
    getStaticParam(&mAttackDistanceOffset_s, "AttackDistanceOffset");
    getStaticParam(&mIsInvincible_s, "IsInvincible");
    getStaticParam(&mIsIncrementHitOnMiss_s, "IsIncrementHitOnMiss");
}

}  // namespace uking::ai
