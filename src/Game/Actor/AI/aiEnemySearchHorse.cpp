#include "Game/Actor/AI/aiEnemySearchHorse.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

// NON_MATCHING: The two pairs of static parameter pointers are zeroed in the opposite order.
EnemySearchHorse::EnemySearchHorse(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemySearchHorse::~EnemySearchHorse() = default;

bool EnemySearchHorse::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

bool EnemySearchHorse::isFailed() const {
    return Ai::isFailed() || (isCurrentChild("馬未発見") && getCurrentChild()->isFailed());
}

bool EnemySearchHorse::isFinished() const {
    return Ai::isFinished() || (isCurrentChild("馬未発見") && getCurrentChild()->isFinished());
}

void EnemySearchHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    mRepathTimer.reset(static_cast<f32>(*mRepathTime_s));
    if (!tryKeepGoingStraight())
        changeToHorseNotFound(params);
}

void EnemySearchHorse::changeToHorseNotFound(ksys::act::ai::InlineParamPack* params) {
    mHorse.reset();
    changeChild("馬未発見", params);
}

// NON_MATCHING: The address of mAngerTarget is computed after fetching the player link.
void EnemySearchHorse::changeToAnger() {
    ksys::act::ai::InlineParamPack params;
    if (mHorse.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mHorse, &accessor);
        sead::Vector3f pos;
        accessor.getActorMtx().getTranslation(pos);
        params.addVec3(pos, "TargetPos", -1);
        mAngerTarget = mHorse;
        mHorse.reset();
    } else {
        addPlayerPosToParamPack(&params, "TargetPos");
        mAngerTarget = act::PlayerInfo::getSomeProcLink();
    }
    changeChild("怒り", &params);
}

// NON_MATCHING: The two ride state tests do not spill their intermediate values to the stack.
bool EnemySearchHorse::isHorseRideableAndReachable(ksys::act::BaseProcLink* link) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    auto* horse = ksys::act::acc::getHorseOptions(accessor);
    if (!horse || (horse->mProcLink.mRideState & 0xff) != 0 ||
        horse->mProcLink.mAppliedRideState != 2 || accessor.actorGetLife() < 1 ||
        (horse->mProcLink.mRideState & 0x100) || act::isHorseWithFlags(accessor, 0x18)) {
        return false;
    }

    const auto pos = mActor->getMtx().getTranslation();
    const f32 distance = (pos - accessor.getActorMtx().getTranslation()).length();
    if (distance > *mSearchDist_s)
        return false;

    auto* actor = mActor;
    if (hasEnemyTarget(actor)) {
        const auto* target = getEnemyTargetPos(actor);
        if ((*target - actor->getMtx().getTranslation()).length() < distance)
            return false;
    }
    sead::Vector3f horse_pos;
    accessor.getActorMtx().getTranslation(horse_pos);
    return act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &horse_pos, nullptr, -1);
}

void EnemySearchHorse::changeToGoStraightOrHorseNotFound() {
    ksys::act::ai::InlineParamPack params;
    if (mHorse.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mHorse, &accessor);
        sead::Vector3f pos;
        accessor.getActorMtx().getTranslation(pos);
        params.addVec3(pos, "TargetPos", -1);
        changeChild("直進", &params);
    } else {
        changeToHorseNotFound();
    }
}

// NON_MATCHING: The signed life check is emitted as life <= 0 instead of life < 1.
bool EnemySearchHorse::tryKeepGoingStraight() {
    if (!*mNoWeaponRiding_s && isUnarmed(mActor))
        return false;

    if (isCurrentChild("直進") && mHorse.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mHorse, &accessor);
        if (accessor.actorGetLife() < 1) {
            mHorse.reset();
        } else {
            sead::Vector3f pos;
            accessor.getActorMtx().getTranslation(pos);
            if (act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &pos, nullptr, -1))
                return true;
        }
    }

    if (!findReachableRideableHorse(this, &mHorse))
        return false;
    if (!isCurrentChild("直進"))
        changeToGoStraightOrHorseNotFound();
    return true;
}

void EnemySearchHorse::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemySearchHorse::loadParams_() {
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchDist_s, "SearchDist");
    getStaticParam(&mRideRadius_s, "RideRadius");
    getStaticParam(&mNoWeaponRiding_s, "NoWeaponRiding");
}

}  // namespace uking::ai
