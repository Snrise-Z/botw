#include "Game/Actor/AI/aiNPCChasePlayerBlueFire.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiIsPlayerActorFilter.h"
#include "Game/Actor/Player/actIPlayer.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::ai {

NPCChasePlayerBlueFire::NPCChasePlayerBlueFire(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTimer(mActor) {
    mTimer.reset(0.0f, 0.0f);
}

NPCChasePlayerBlueFire::~NPCChasePlayerBlueFire() = default;

bool NPCChasePlayerBlueFire::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NPCChasePlayerBlueFire::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsPathRest", -1);
    changeChild("Wander", &pack);
}

void NPCChasePlayerBlueFire::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: codegen only. The original re-tests isCurrentChild("追跡") in the shared tail and
// duplicates the setDynamicParam(target_pos, "TargetPos") call for both outcomes of that (side
// effect-free, hence redundant) test, whereas this build emits the call once. The target position
// is also moved through general-purpose instead of vector registers, and the stores are scheduled
// differently.
void NPCChasePlayerBlueFire::calc_() {
    auto* child = getCurrentChild();

    if (isCurrentChild("Wander")) {
        if (checkNearbyPlayerChaseConditions())
            changeToChaseChild();
        return;
    }

    sead::Vector3f target_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        target_pos = accessor.hasProc() ? accessor.getActorMtx().getTranslation() :
                                          mActor->getMtx().getTranslation();
    }

    const sead::Vector3f& self_pos = mActor->getMtx().getTranslation();

    auto* weapon = ksys::act::ActorSystem::instance()->getPlayerIPlayer()->getEquippedSword();
    auto* chemical = weapon ? weapon->getChemicalStuff() : nullptr;
    auto* mgr = AutoPlacementMgr::instance();

    const f32 dx = target_pos.x - self_pos.x;
    const f32 dy = target_pos.y - self_pos.y;
    const f32 dz = target_pos.z - self_pos.z;

    if (chemical && chemical->mElementState == ksys::act::ElementState::Burning &&
        ((chemical->mFlags >> 20) & 1) && mgr &&
        mgr->isPosInNonAutoPlacementArea(target_pos, false) &&
        sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz) < *mLostDist_s &&
        mgr->queryWaterDepth(target_pos) < 0.1f) {
        const f32 hdx = target_pos.x - self_pos.x;
        const f32 hdz = target_pos.z - self_pos.z;
        const f32 hdist = sead::Mathf::sqrt(hdx * hdx + hdz * hdz);

        if (isCurrentChild("接近待機")) {
            if (hdist > *mLeaveDist_s)
                changeToChaseChild();
            else
                child->setDynamicParam(target_pos, "TargetPos");
            return;
        }

        if (!isCurrentChild("追跡")) {
            changeToChaseChild();
            return;
        }

        if (hdist < *mNearDist_s) {
            changeToApproachWaitChild();
            return;
        }

        if (isCurrentChild("追跡") && !child->isFinished() && !child->isFailed())
            child->setDynamicParam(target_pos, "TargetPos");
        else
            changeToChaseChild();
        return;
    }

    if (!isCurrentChild("見失い")) {
        changeToLostSightChild();
        return;
    }

    mTimer.update();
    if (mTimer.getValue() <= sead::Mathf::epsilon()) {
        ksys::act::ai::InlineParamPack pack;
        pack.addBool(false, "IsPathRest", -1);
        changeChild("Wander", &pack);
        return;
    }

    child->setDynamicParam(target_pos, "TargetPos");
}

// NON_MATCHING: register allocation only; the original keeps the intermediate result flags in
// separate registers, so the final boolean combination is laid out differently.
bool NPCChasePlayerBlueFire::checkNearbyPlayerChaseConditions() {
    auto* awareness = mActor->getAwareness();
    if (!awareness)
        return false;

    ksys::act::BaseProcLink* target_link = nullptr;
    IsPlayerActorFilter filter;
    s32 sensor_idx = 0;
    while (auto* sensor = awareness->getSensor(sensor_idx)) {
        auto* source = sensor->getSourcePool().getNextSource(&filter);
        if (!source)
            break;

        // Only the sight sensor is queried once; the search continues with the hearing sensor.
        sensor_idx = 1;

        if (source->getDistance() < *mLostDist_s)
            target_link = &source->getTargetLink();
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    if (!target_link || !ksys::act::acquireActor(target_link, &accessor))
        return false;
    if (!accessor.isPlayerProfile())
        return false;

    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);

    auto* weapon = ksys::act::ActorSystem::instance()->getPlayerIPlayer()->getEquippedSword();
    if (!weapon)
        return false;
    auto* chemical = weapon->getChemicalStuff();
    if (!chemical || chemical->mElementState != ksys::act::ElementState::Burning ||
        !((chemical->mFlags >> 20) & 1))
        return false;

    auto* mgr = AutoPlacementMgr::instance();
    if (!mgr || !mgr->isPosInNonAutoPlacementArea(target_pos, false))
        return false;

    const sead::Vector3f& self_pos = mActor->getMtx().getTranslation();
    const f32 dx = target_pos.x - self_pos.x;
    const f32 dy = target_pos.y - self_pos.y;
    const f32 dz = target_pos.z - self_pos.z;
    if (sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz) >= *mLostDist_s)
        return false;

    if (mgr->queryWaterDepth(target_pos) >= 0.1f)
        return false;

    return true;
}

// NON_MATCHING: the target position vector is materialised in general-purpose registers instead
// of a vector register (register allocation only).
void NPCChasePlayerBlueFire::changeToChaseChild() {
    sead::Vector3f target_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        target_pos = accessor.hasProc() ? accessor.getActorMtx().getTranslation() :
                                          mActor->getMtx().getTranslation();
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("追跡", &pack);
}

// NON_MATCHING: the target position vector is materialised in general-purpose registers instead
// of a vector register (register allocation only).
void NPCChasePlayerBlueFire::changeToApproachWaitChild() {
    sead::Vector3f target_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        target_pos = accessor.hasProc() ? accessor.getActorMtx().getTranslation() :
                                          mActor->getMtx().getTranslation();
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addBool(false, "TerrorOccurring", -1);
    changeChild("接近待機", &pack);
}

// NON_MATCHING: the target position vector is materialised in general-purpose registers instead
// of a vector register (register allocation only).
void NPCChasePlayerBlueFire::changeToLostSightChild() {
    sead::Vector3f target_pos;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        target_pos = accessor.hasProc() ? accessor.getActorMtx().getTranslation() :
                                          mActor->getMtx().getTranslation();
    }

    mTimer.reset(static_cast<f32>(*mLostTimer_s), -1.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addBool(false, "TerrorOccurring", -1);
    changeChild("見失い", &pack);
}

void NPCChasePlayerBlueFire::loadParams_() {
    getStaticParam(&mLostTimer_s, "LostTimer");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mLeaveDist_s, "LeaveDist");
    getStaticParam(&mLostDist_s, "LostDist");
}

}  // namespace uking::ai
