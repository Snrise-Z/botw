#include "Game/Actor/AI/aiGuardHomePosNormal.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiTargetInfo.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

// Maps a notice index to the notice type it corresponds to.
static const s32 cNoticeTypes[] = {0, 1, 2, 3, 11, 9, 4, 5, 6, 7, 8, 10};

GuardHomePosNormal::GuardHomePosNormal(const InitArg& arg) : LandHumEnemyNormal(arg) {}

GuardHomePosNormal::~GuardHomePosNormal() = default;

bool GuardHomePosNormal::init_(sead::Heap* heap) {
    return LandHumEnemyNormal::init_(heap);
}

void GuardHomePosNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    LandHumEnemyNormal::enter_(params);
    recordActorPosAsNoticePos();
    mSuspiciousObjectLink.reset();
}

void GuardHomePosNormal::leave_() {
    LandHumEnemyNormal::leave_();
}

void GuardHomePosNormal::loadParams_() {
    LandHumEnemyNormal::loadParams_();
}

void GuardHomePosNormal::calc_() {
    LandHumEnemyNormal::calc_();
}

void GuardHomePosNormal::recordActorPosAsNoticePos() {
    getActor()->getMtx().getTranslation(mNoticePos);
}

s32 GuardHomePosNormal::getNoticeType(s32 index) {
    return cNoticeTypes[index];
}

s32 GuardHomePosNormal::getNumNoticeTypes() {
    return 12;
}

bool GuardHomePosNormal::isGivingUpOrLost() {
    if (EnemyNormal::isGivingUpOrLost())
        return true;
    return isCurrentChild("不審物排除後");
}

void GuardHomePosNormal::updateChildTarget() {
    auto* child = getCurrentChild();
    if (!isCurrentChild("不審物発見")) {
        LandHumEnemyNormal::updateChildTarget();
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mSuspiciousObjectLink, &accessor);
    sead::Vector3f pos;
    accessor.getActorMtx().getTranslation(pos);

    child->setDynamicParam(mSuspiciousObjectLink, "TargetActor");
    child->setDynamicParam(pos, "TargetPos");
}

// NON_MATCHING: the compiler keeps the AI, actor and source pointers in different local slots
// and spills one additional value; the logic is identical.
bool GuardHomePosNormal::canReachNoticedTarget(ksys::act::AwarenessSource* source) {
    if (!source)
        return false;
    if (!getActor())
        return false;

    ksys::act::BaseProcLink* link = &source->getTargetLink();
    if (isLinkInGroup(link))
        return false;

    {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (accessor.checkFlag2(0x1e))
            return false;
        if (accessor.isInCarryBox())
            return false;
    }

    if (isCatchTargetUncatchable(link, 999.0f, 999.0f, sead::Mathf::pi(), getActor()))
        return false;

    sead::Vector3f actor_pos;
    getActor()->getMtx().getTranslation(actor_pos);
    sead::Vector3f source_pos;
    source->getMtx().getTranslation(source_pos);

    f32 tolerance;
    if (auto* nav = getActor()->getNavMeshCharacter())
        tolerance = nav->getSearchRadius() * nav->getSearchRadiusScale();
    else
        tolerance = 3.0f;

    return uking::act::checkNavMeshLineOfSightPosToPosWithTolerance(actor_pos, source_pos, nullptr,
                                                                    tolerance, 2.0f);
}

bool GuardHomePosNormal::findReachableNoticedTarget(ksys::act::AwarenessFilter* filter,
                                                    TargetInfo* target) {
    auto* actor = getActor();
    if (!actor)
        return false;

    auto* awareness = actor->getAwareness();
    if (!awareness)
        return false;

    ksys::act::AwarenessSource* source = nullptr;
    while (awareness->mWorrySensor &&
           (source = awareness->mWorrySensor->getSourcePool().getNextSource(filter))) {
        if (canReachNoticedTarget(source)) {
            initNoticeTargetFromAwarenessInstance(target, source);
            return true;
        }
    }

    filter->mIndex = -1;
    while (awareness->mSightSensor &&
           (source = awareness->mSightSensor->getSourcePool().getNextSource(filter))) {
        if (canReachNoticedTarget(source)) {
            initNoticeTargetFromAwarenessInstance(target, source);
            return true;
        }
    }

    return false;
}

bool GuardHomePosNormal::findNoticedTarget(TargetInfo* target, NextState& next) {
    auto* links = getEnemyOrNpcNoticedActorLinks(getActor());
    if (links) {
        const sead::Vector3f pos = getActor()->getMtx().getTranslation();
        auto* link = uking::act::findNearestLinkedActorByFlags(links, 0x80, pos);
        if (link->hasProcInCalcState()) {
            target->mFlags |= 4;
            setTargetFromActorLink(target, link);
            return true;
        }
    }

    IsPlayerPutWeaponOrRemoteBombSearchTargetFilter filter;
    return findReachableNoticedTarget(&filter, target);
}

void GuardHomePosNormal::changeToFindSuspiciousObjectChild(TargetInfo* target) {
    mStateFlags &= ~0x8;

    if (target->mFlags & 4) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor()))
            enemy->mSuspiciousObjectTime = 15.0f;
    }

    ksys::act::ai::InlineParamPack params;
    params.addActor(*target->mLink, "TargetActor", -1);
    params.addVec3(target->mPosition, "TargetPos", -1);
    changeChild("不審物発見", &params);
}

bool GuardHomePosNormal::findNoticeTarget(TargetInfo* target, NextState& next) {
    if (next.state == 11)
        return findNoticedTarget(target, next);
    return LandHumEnemyNormal::findNoticeTarget(target, next);
}

void GuardHomePosNormal::setNoticeTarget(s32 notice_type, TargetInfo* target) {
    if (notice_type != 11) {
        LandHumEnemyNormal::setNoticeTarget(notice_type, target);
        return;
    }

    if (!isCurrentChild("音気づき") && !isCurrentChild("諦め") && !isCurrentChild("不審物発見") &&
        !isCurrentChild("不審物排除後")) {
        recordActorPosAsNoticePos();
    }

    if (auto* links = getEnemyOrNpcNoticedActorLinks(getActor()))
        uking::act::addNoticedActorLink(links, target->mLink, 0x80);

    mSuspiciousObjectLink = *target->mLink;
}

void GuardHomePosNormal::onNoticeTargetSet(s32 notice_type, TargetInfo* target) {
    if (notice_type == 11) {
        changeToFindSuspiciousObjectChild(target);
        return;
    }
    LandHumEnemyNormal::onNoticeTargetSet(notice_type, target);
}

void GuardHomePosNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    if (isCurrentChild("音気づき")) {
        if (getNoticeType(notice_type) == 11) {
            auto* links = getEnemyOrNpcNoticedActorLinks(getActor());
            if (links && !uking::act::noNoticedActorLinkHasFlags(links, 0x80)) {
                out.state = -1;
                return;
            }
        }
        LandHumEnemyNormal::getNoticeResponse(out, notice_type);
        return;
    }

    if (isCurrentChild("気配気づき")) {
        if (getNoticeType(notice_type) == 11) {
            out.state = -1;
            return;
        }
        LandHumEnemyNormal::getNoticeResponse(out, notice_type);
        return;
    }

    if (isCurrentChild("不審物発見")) {
        const s32 type = getNoticeType(notice_type);
        switch (type) {
        case 4:
        case 6:
        case 7:
        case 10:
        case 11:
            out.state = -1;
            break;
        default:
            out.state = type;
            break;
        }
        return;
    }

    LandHumEnemyNormal::getNoticeResponse(out, notice_type);
}

void GuardHomePosNormal::getNextStateOnChildEnd(NextState& out) {
    if (isCurrentChild("不審物発見"))
        out.state = 3;
    else
        LandHumEnemyNormal::getNextStateOnChildEnd(out);
}

void GuardHomePosNormal::getNextStateOnChildChangeable(NextState& out) {
    if (!isCurrentChild("不審物発見")) {
        LandHumEnemyNormal::getNextStateOnChildChangeable(out);
        return;
    }

    if (!mSuspiciousObjectLink.hasProcInCalcState())
        out.state = 3;

    auto* links = getEnemyOrNpcNoticedActorLinks(getActor());

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mSuspiciousObjectLink, &accessor);
    if (accessor.checkFlag2(0x1e)) {
        out.state = 3;
        if (links)
            uking::act::removeNoticedActorLinkFlagsFromAll(links, 0x80);
    }
    if (accessor.isInCarryBox()) {
        out.state = 3;
        if (links)
            uking::act::removeNoticedActorLinkFlagsFromAll(links, 0x80);
    }
    if (isCatchTargetUncatchable(&mSuspiciousObjectLink, 999.0f, 999.0f, sead::Mathf::pi(),
                                 getActor())) {
        out.state = 3;
        if (links)
            uking::act::removeNoticedActorLinkFlagsFromAll(links, 0x80);
    }
}

void GuardHomePosNormal::applyNextStateFlags(NextState& out) {
    if (out.state == 3) {
        mSuspiciousObjectLink.reset();
        return;
    }
    EnemyNormal::applyNextStateFlags(out);
}

bool GuardHomePosNormal::overrideNextState(NextState& out) {
    if (out.state != 3)
        return false;

    mStateFlags &= ~0x8;

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mNoticePos, "TargetPos", -1);
    changeChild("不審物排除後", &params);
    return true;
}

bool GuardHomePosNormal::isLinkInGroup(ksys::act::BaseProcLink* link) {
    return false;
}

}  // namespace uking::ai
