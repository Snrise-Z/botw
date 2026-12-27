#include "Game/Actor/AI/aiUnarmedEnemyNoiseTarget.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

namespace {

uking::act::Weapon* getSearchedWeapon(ksys::act::BaseProcLink& link) {
    if (!link.hasProc())
        return nullptr;
    auto* actor = sead::DynamicCast<ksys::act::Actor>(link.getProc(nullptr, nullptr));
    return sead::DynamicCast<uking::act::Weapon>(actor);
}

bool canReachWeapon(ksys::act::Actor* actor, ksys::act::BaseProcLink& link) {
    if (!actor)
        return false;
    if (uking::act::hasBodyHitFromLink(actor, &link))
        return true;
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    const auto offset = accessor.getActorMtx().getTranslation() - actor->getMtx().getTranslation();
    return offset.squaredLength() < 2.0f;
}

void clearWeaponSlot(uking::act::Enemy* enemy, s32 slot) {
    enemy->getWeaponSlotLink(slot).reset();
    enemy->resetEquippedWeaponSlotMaybe(u32(slot) & 0x1f);
}

}  // namespace

// The current SEAD list aligns its private node storage four bytes later. The list header,
// node stride, capacity and following timer are unchanged.
UnarmedEnemyNoiseTarget::UnarmedEnemyNoiseTarget(const InitArg& arg) : NavMove(arg) {}

UnarmedEnemyNoiseTarget::~UnarmedEnemyNoiseTarget() = default;

// NON_MATCHING: SEAD clears each candidate through its virtual destructor. Both searches
// construct only AwarenessSource objects, so this calls the same destructor as the direct call.
void UnarmedEnemyNoiseTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mLastTargetPos = *getEnemyTargetPos(mActor);
    mWeaponCandidates.clear();
    mLostTimer = static_cast<f32>(*mLostTime_s);
    NavMove::enter_(params);
}

// NON_MATCHING: Clang reverses the two target-state comparisons and schedules the actor
// and target coordinate loads differently in the two retreat distance tests.
void UnarmedEnemyNoiseTarget::calc_() {
    auto* actor = mActor;
    bool has_target;
    if (*mLostTime_s >= 0) {
        const s32 state = getEnemyTargetStateMaybe(actor);
        has_target = hasEnemyTarget(actor) && (state == 2 || state == 5);
    } else {
        has_target = hasEnemyTarget(actor);
    }
    if (has_target) {
        mLostTimer = static_cast<f32>(*mLostTime_s);
        mLastTargetPos = *getEnemyTargetPos(mActor);
    } else {
        ksys::Timer::update(&mLostTimer, -1.0f);
    }

    NavMove::calc_();
    if (isCurrentChildGoStraightOrMove()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        sead::Vector3f pos;
        if (mSearchedWeaponLink.hasProc()) {
            ksys::act::acquireActor(&mSearchedWeaponLink, &accessor);
            accessor.getActorMtx().getTranslation(pos);
        } else {
            pos = *getEnemyTargetPos(mActor);
        }
        setBoneControlLookAtPos(mActor, pos);
    } else {
        clearBoneControlLookAt(mActor);
    }

    const auto changeWithTarget = [this](const char* name) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mLastTargetPos, "TargetPos", -1);
        changeChild(name, &pack);
    };
    const auto shouldRetreat = [this] {
        const auto delta = *getEnemyTargetPos(mActor) - mActor->getMtx().getTranslation();
        const f32 range = *mFarDist_s + uking::act::getWeaponAttackRange(mActor, *mWeaponIdx_s);
        return delta.squaredLength() < sead::Mathf::square(range);
    };

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (mLostTimer <= 0.0f) {
            setFailed();
            return;
        }
        if (isCurrentChild("後退")) {
            changeWithTarget("騒ぐ");
        } else if (isCurrentChild("探す") || isCurrentChild("怒り")) {
            if (refreshTargetWeapon())
                return;
            if (shouldRetreat())
                changeWithTarget("後退");
            else
                changeWithTarget("騒ぐ");
        } else if (isCurrentChild("武器発見")) {
            if (child->isFinished())
                changeChild("待機", nullptr);
            else
                changeToAngerChild();
        } else if (!isCurrentChildGoStraightOrMove()) {
            if (!getCurrentChild()->isFinished())
                setFailed();
            else if (!refreshTargetWeapon())
                changeChild("探す", nullptr);
        }
        return;
    }

    if (!child->isChangeable())
        return;
    if (isCurrentChild("探す")) {
        refreshTargetWeapon();
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    } else if (isCurrentChild("騒ぐ")) {
        if (!refreshTargetWeapon()) {
            if (mLostTimer <= 0.0f)
                setFailed();
            else if (shouldRetreat())
                changeWithTarget("後退");
        }
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
    } else if (isCurrentChild("後退")) {
        if (!refreshTargetWeapon() && mLostTimer <= 0.0f)
            setFailed();
    } else if (isCurrentChild("怒り") && mAngerTargetLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mAngerTargetLink, &accessor);
        const auto pos = accessor.getActorMtx().getTranslation();
        getCurrentChild()->setDynamicParam(pos, "TargetPos");
    }
}

inline void UnarmedEnemyNoiseTarget::setSearchedWeapon(const ksys::act::BaseProcLink& link) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        enemy->removeSearchedWeaponLink(mSearchedWeaponLink);
        enemy->addSearchedWeaponLink(link);
    }
    mSearchedWeaponLink = link;
}

// NON_MATCHING: Clang reuses the two searches' local list storage and shares the path request.
// SEAD aligns the temporary nodes and dispatches the AwarenessSource destructor virtually;
// the path copy and iteration follow the links, not the backing storage addresses.
bool UnarmedEnemyNoiseTarget::refreshTargetWeapon() {
    if (isCurrentChildGoStraightOrMove() && mSearchedWeaponLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mSearchedWeaponLink, &accessor);
        const auto pos = accessor.getActorMtx().getTranslation();
        if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &pos, nullptr, -1)) {
            if (isCurrentChildMove())
                changeToMoveToTargetPos(pos);
            return true;
        }
    }

    const auto search = [this](auto collect) {
        mWeaponCandidates.clear();
        TargetPosList positions;
        collect();
        if (mWeaponCandidates.isEmpty())
            return false;

        for (auto& candidate : mWeaponCandidates) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&candidate.getTargetLink(), &accessor);
            const auto pos = accessor.getActorMtx().getTranslation();
            if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &pos, nullptr, -1)) {
                setSearchedWeapon(candidate.getTargetLink());
                if (!isCurrentChildGoStraight())
                    changeToMoveToTargetPos(pos);
                return true;
            }
            positions.emplaceBack(pos);
        }
        if (!isCurrentChildGoStraightOrMove())
            changeToLookAround();
        TargetPosList path_candidates;
        copyTargetPosList(path_candidates, positions);
        requestPathToCandidates(path_candidates);
        return true;
    };

    // Only try the fallback search if the nearby search found no candidates at all.
    return search([this] { collectNearbyWeaponCandidates(); }) ||
           search([this] { collectUsableWeaponCandidates(); });
}

// NON_MATCHING: Clang lays out the fallback player block before the weapon position block
// and keeps the explicit five-bit mask on the slot used in the equipped-weapon bit shift.
void UnarmedEnemyNoiseTarget::changeToAngerChild() {
    ksys::act::ai::InlineParamPack pack;
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy && enemy->isWeaponSlotTakenByPlayerMaybe(*mWeaponIdx_s)) {
        addPlayerPosToParamPack(&pack, "TargetPos");
        mAngerTargetLink = uking::act::PlayerInfo::getSomeProcLink();
    } else if (mSearchedWeaponLink.hasProc()) {
        // A live searched-weapon link must refer to an actor.
        auto* weapon =
            sead::DynamicCast<ksys::act::Actor>(mSearchedWeaponLink.getProc(nullptr, nullptr));
        pack.addVec3(weapon->getMtx().getTranslation(), "TargetPos", -1);
        mAngerTargetLink = mSearchedWeaponLink;
    } else {
        addPlayerPosToParamPack(&pack, "TargetPos");
        mAngerTargetLink = uking::act::PlayerInfo::getSomeProcLink();
    }
    if (enemy)
        clearWeaponSlot(enemy, *mWeaponIdx_s);
    changeChild("怒り", &pack);
}

// NON_MATCHING: ObjList::clear dispatches the AwarenessSource destructor virtually rather
// than directly, using one fewer saved register for the node and free-list pointers.
void UnarmedEnemyNoiseTarget::leave_() {
    NavMove::leave_();
    clearBoneControlLookAt(mActor);
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        enemy->removeSearchedWeapon(getEquippedWeaponByIdx(enemy, *mWeaponIdx_s));
        enemy->removeSearchedWeaponLink(mSearchedWeaponLink);
    }
    mWeaponCandidates.clear();
}

void UnarmedEnemyNoiseTarget::changeToWeaponFound() {
    ksys::act::ai::InlineParamPack pack;
    auto* weapon =
        sead::DynamicCast<ksys::act::Actor>(mSearchedWeaponLink.getProc(nullptr, nullptr));
    pack.acquireActor(weapon, "TargetWeapon", -1);
    changeChild("武器発見", &pack);
}

void UnarmedEnemyNoiseTarget::changeToMove(const sead::Vector3f& pos) {
    selectNearestCandidateWeapon();
    NavMove::changeToMove(pos);
}

// NON_MATCHING: Clang swaps the initial calculations of the first candidate and end iterator.
void UnarmedEnemyNoiseTarget::selectNearestCandidateWeapon() {
    ksys::act::BaseProcLink* selected = nullptr;
    if (auto* nav = mActor->getNavMeshCharacter()) {
        const auto goal = nav->getSearchGoalPos();
        f32 nearest = sead::Mathf::maxNumber();
        for (auto& candidate : mWeaponCandidates) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&candidate.getTargetLink(), &accessor);
            const f32 distance = (goal - accessor.getActorMtx().getTranslation()).length();
            if (distance <= nearest) {
                nearest = distance;
                selected = &candidate.getTargetLink();
            }
        }
    }
    setSearchedWeapon(selected ? *selected : ksys::act::getDummyBaseProcLink());
}

// NON_MATCHING: Clang uses distinct stack slots for the two weapon positions, keeps the
// explicit five-bit shift masks and drops the redundant truncation of the u16 mask test.
void UnarmedEnemyNoiseTarget::searchTargetPos() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->removeSearchedWeaponLink(mSearchedWeaponLink);
    mSearchedWeaponLink.reset();
    mRepathTimer.reset(static_cast<f32>(*mRepathTime_s));

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy && enemy->getWeaponSlotLink(*mWeaponIdx_s).hasProc()) {
        auto* weapon = sead::DynamicCast<uking::act::Weapon>(
            enemy->getWeaponSlotLink(*mWeaponIdx_s).getProc(nullptr, nullptr));
        // Prefer the weapon from the original slot, but never retrieve a shield here.
        if (sead::DynamicCast<uking::act::Weapon>(weapon) && weapon->mWeaponType != 4 &&
            enemy->canEquipWeaponType(weapon->mWeaponType)) {
            const auto pos = weapon->getMtx().getTranslation();
            if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &pos, nullptr, -1)) {
                if (auto* owner = sead::DynamicCast<uking::act::Enemy>(mActor)) {
                    owner->removeSearchedWeaponLink(mSearchedWeaponLink);
                    owner->addSearchedWeapon(weapon);
                }
                mSearchedWeaponLink.acquire(weapon, false);
                changeToMoveToTargetPos(weapon->getMtx().getTranslation());
                return;
            }
        }
        clearWeaponSlot(enemy, *mWeaponIdx_s);
    }
    if (!refreshTargetWeapon())
        changeChild("探す", nullptr);
}

// NON_MATCHING: Clang stores the weapon position before preparing the other line-of-sight
// arguments, instead of interleaving those operations.
void UnarmedEnemyNoiseTarget::updateTarget() {
    auto* weapon = getSearchedWeapon(mSearchedWeaponLink);
    if (!weapon) {
        setFailed();
        return;
    }
    if (isCatchTargetUncatchable(&mSearchedWeaponLink, 999.0f, 999.0f, sead::Mathf::pi(), mActor)) {
        const auto pos = weapon->getMtx().getTranslation();
        if (uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &pos, nullptr, -1)) {
            changeToAngerChild();
            return;
        }
    }
    if (canReachWeapon(mActor, mSearchedWeaponLink)) {
        changeToWeaponFound();
        return;
    }

    getCurrentChild()->setDynamicParam(weapon->getMtx().getTranslation(), "TargetPos");
    mRepathTimer.update();
    if (mRepathTimer.value <= sead::Mathf::epsilon()) {
        if (!refreshTargetWeapon())
            changeChild("探す", nullptr);
        mRepathTimer.reset(static_cast<f32>(*mRepathTime_s));
    }
    switch (getPathState()) {
    case 1:
        clearPathState();
        selectNearestCandidateWeapon();
        break;
    case 2:
        clearPathState();
        changeChild("探す", nullptr);
        break;
    }
}

void UnarmedEnemyNoiseTarget::onMoveFinished() {
    if (!getSearchedWeapon(mSearchedWeaponLink)) {
        setFailed();
        return;
    }
    if (isCatchTargetUncatchable(&mSearchedWeaponLink, 999.0f, 999.0f, sead::Mathf::pi(), mActor)) {
        changeToAngerChild();
        return;
    }
    if (canReachWeapon(mActor, mSearchedWeaponLink))
        changeToWeaponFound();
    else
        changeChild("探す", nullptr);
}

void UnarmedEnemyNoiseTarget::loadParams_() {
    NavMove::loadParams_();
    getStaticParam(&mLostTime_s, "LostTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getStaticParam(&mSearchWeaponDist_s, "SearchWeaponDist");
    getStaticParam(&mSearchBaseWeaponDist_s, "SearchBaseWeaponDist");
    getStaticParam(&mAbsorpDist_s, "AbsorpDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mSearchWeaponTargetDist_s, "SearchWeaponTargetDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
