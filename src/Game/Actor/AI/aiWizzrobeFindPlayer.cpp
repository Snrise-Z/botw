#include "Game/Actor/AI/aiWizzrobeFindPlayer.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WizzrobeFindPlayer::WizzrobeFindPlayer(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WizzrobeFindPlayer::~WizzrobeFindPlayer() = default;

bool WizzrobeFindPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WizzrobeFindPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    *mIsWizzrobeInBattleAreaFlag_a = true;
    auto* actor = mActor;
    setBoneControlLookAtPosWithFlags(actor, *getEnemyTargetAttentionPos(actor), true, true);
    if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsAware))
        changeToBattleChild();
    else
        changeToNoticeChild();
}

void WizzrobeFindPlayer::changeToBattleChild() {
    auto* actor = mActor;
    actor->requestNoticeUIState(0, 0.0f);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(actor), "TargetPos", -1);
    changeChild("戦闘", &pack);
}

void WizzrobeFindPlayer::changeToNoticeChild() {
    mActor->requestNoticeUIState(4, 0.0f);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("気づき", &pack);
}

// NON_MATCHING: the XZ distance calculations are scheduled differently and the final test
// branches to the success block instead of falling through to it.
bool WizzrobeFindPlayer::isTargetWithinFindRange() const {
    auto* actor = mActor;
    if (!hasEnemyTarget(actor))
        return false;
    const auto& target = *getEnemyTargetPos(actor);
    const auto pos = actor->getMtx().getTranslation();
    auto* mgr = AutoPlacementMgr::instance();
    if (mgr && mgr->isNonAutoPlacement(target, true))
        return false;

    sead::Vector3f home;
    actor->getHomePos(&home);
    if (*mHomeTerritoryHeight_s > 0.0f) {
        if (sead::Mathf::abs(home.y - pos.y) > *mHomeTerritoryHeight_s ||
            sead::Mathf::abs(home.y - target.y) > *mHomeTerritoryHeight_s)
            return false;
    }
    const auto distanceSquaredXZ = [](const sead::Vector3f& a, const sead::Vector3f& b) {
        return sead::Mathf::square(a.x - b.x) + sead::Mathf::square(a.z - b.z);
    };
    if (*mHomeTerritoryWidth_s > 0.0f) {
        if (distanceSquaredXZ(home, target) > sead::Mathf::square(*mHomeTerritoryWidth_s) ||
            distanceSquaredXZ(home, pos) > sead::Mathf::square(*mHomeTerritoryWidth_s))
            return false;
    }
    if (*mBattleTerritoryWidth_s > 0.0f) {
        if (distanceSquaredXZ(pos, target) > sead::Mathf::square(*mBattleTerritoryWidth_s))
            return false;
    }
    return true;
}

void WizzrobeFindPlayer::updateLookAtAndTargetPos() {
    auto* actor = mActor;
    auto* child = getCurrentChild();
    if (!child)
        return;
    if (isCurrentChild("戦闘")) {
        const auto pos = *getEnemyTargetAttentionPos(actor);
        setBoneControlLookAtPos(actor, pos);
        child->setDynamicParam(*getEnemyTargetPos(actor), "TargetPos");
    } else {
        const auto pos = *getEnemyNoticePos(actor);
        setBoneControlLookAtPos(actor, pos);
        child->setDynamicParam(pos, "TargetPos");
    }
}

void WizzrobeFindPlayer::leave_() {
    auto* actor = mActor;
    actor->requestNoticeUIState(0, 0.0f);
    clearBoneControlLookAt(actor);
    clearBoneControlLookAtPosFlag10Maybe(actor);
    *mIsWizzrobeInBattleAreaFlag_a = true;
}

void WizzrobeFindPlayer::loadParams_() {
    getStaticParam(&mHomeTerritoryWidth_s, "HomeTerritoryWidth");
    getStaticParam(&mHomeTerritoryHeight_s, "HomeTerritoryHeight");
    getStaticParam(&mBattleTerritoryWidth_s, "BattleTerritoryWidth");
    getAITreeVariable(&mIsWizzrobeInBattleAreaFlag_a, "IsWizzrobeInBattleAreaFlag");
}

}  // namespace uking::ai
