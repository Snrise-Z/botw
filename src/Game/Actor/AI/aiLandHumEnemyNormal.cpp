#include "Game/Actor/AI/aiLandHumEnemyNormal.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiIsFlyingBalloonActorFilter.h"
#include "Game/Actor/AI/aiTargetInfo.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"

namespace uking::ai {

// Maps a notice index to the notice type it corresponds to.
static const s32 cNoticeTypes[] = {0, 1, 2, 3, 9, 10, 4, 5, 6, 7, 8};

LandHumEnemyNormal::LandHumEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

LandHumEnemyNormal::~LandHumEnemyNormal() = default;

bool LandHumEnemyNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void LandHumEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void LandHumEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void LandHumEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
    getStaticParam(&mTerrorIgnoreDist_s, "TerrorIgnoreDist");
    getStaticParam(&mExplosivesSearchDist_s, "ExplosivesSearchDist");
    getStaticParam(&mExplosivesSearchSpeed_s, "ExplosivesSearchSpeed");
    getStaticParam(&mExplosivesSearchAng_s, "ExplosivesSearchAng");
}

void LandHumEnemyNormal::calc_() {
    EnemyNormal::calc_();
}

s32 LandHumEnemyNormal::getNoticeType(s32 index) {
    return cNoticeTypes[index];
}

s32 LandHumEnemyNormal::getNumNoticeTypes() {
    return 11;
}

// NON_MATCHING: the compiler assigns the locals to different registers and saves one additional
// register; the logic is identical.
bool LandHumEnemyNormal::findTerrorSource(TargetInfo* target, NextState& next) {
    auto* actor = getActor();

    // The base search is skipped when the actor is far enough from its home position.
    bool skipBaseSearch = false;
    if (actor) {
        const sead::Vector3f pos = actor->getMtx().getTranslation();
        sead::Vector3f home;
        actor->getHomePos(&home);
        const f32 dx = pos.x - home.x;
        const f32 dz = pos.z - home.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) >= *mTerrorIgnoreDist_s)
            skipBaseSearch = true;
    }

    if (!skipBaseSearch && EnemyNormal::findTerrorSource(target, next))
        return true;

    const auto* enemy_level = actor->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!enemy_level || !enemy_level->mIsEscapeBomb.ref())
        return false;

    auto* link = findNearbyAwareTarget(*mExplosivesSearchDist_s, *mExplosivesSearchSpeed_s,
                                       *mExplosivesSearchAng_s, actor, true);
    if (!link->hasProcInCalcState())
        return false;

    setTargetFromActorLink(target, link);
    return true;
}

// NON_MATCHING: the compiler orders the two notice state tests the other way around and assigns
// the locals to different registers; the logic is identical.
bool LandHumEnemyNormal::findNoticeTarget(TargetInfo* target, NextState& next) {
    if (next.state == 10) {
        IsFlyingBalloonActorFilter filter;
        auto* source =
            findAwarenessInstanceForNotice(false, &filter, next.flags, (next.noticeFlags >> 6) & 1);
        if (!source)
            return false;

        initNoticeTargetFromAwarenessInstance(target, source);
        return true;
    }

    if (next.state != 9)
        return false;

    auto* actor = getActor();
    auto* nav = actor->getNavMeshCharacter();
    if (nav && (nav->getNavMeshInfo() & 0xffff) == 0x17)
        return false;

    const auto* enemy_level = actor->getParam()->getRes().mGParamList->getEnemyLevel();
    if (!enemy_level || !enemy_level->mIsKickBomb.ref())
        return false;

    auto* link = findNearbyAwareTarget(*mExplosivesSearchDist_s, *mExplosivesSearchSpeed_s,
                                       *mExplosivesSearchAng_s, actor, true);
    if (!link->hasProcInCalcState())
        return false;

    setTargetFromActorLink(target, link);
    return true;
}

void LandHumEnemyNormal::setNoticeTarget(s32 notice_type, TargetInfo* target) {
    if (notice_type == 10) {
        mNoticeTargetLink = *target->mLink;
        return;
    }
    EnemyNormal::setNoticeTarget(notice_type, target);
}

void LandHumEnemyNormal::onNoticeTargetSet(s32 notice_type, TargetInfo* target) {
    if (notice_type == 9)
        changeToDangerAvoidChild(target);
    else if (notice_type == 10)
        changeToFloatingObjectFoundChild(target);
}

// NON_MATCHING: the compiler assigns the locals to different registers and saves one additional
// register; the logic is identical.
void LandHumEnemyNormal::changeToDangerAvoidChild(TargetInfo* target) {
    if (!ksys::act::isPlayerProfile(target->mLink)) {
        auto* links = getEnemyOrNpcNoticedActorLinks(getActor());
        if (links)
            uking::act::addNoticedActorLink(links, target->mLink, 4);
    }

    ksys::act::ai::InlineParamPack params;
    params.addActor(*target->mLink, "TargetActor", -1);
    changeChild("危険回避", &params);
    recordNoticePosAndNotifyLinkedActorsIfNearHome(&target->mPosition);
}

// NON_MATCHING: the compiler merges the three translation component stores into a paired store.
void LandHumEnemyNormal::changeToFloatingObjectFoundChild(TargetInfo* target) {
    ksys::act::ai::InlineParamPack params;
    params.addActor(*target->mLink, "TargetActor", -1);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(target->mLink, &accessor);
    const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
    params.addVec3(pos, "TargetPos", -1);

    changeChild("浮遊物発見", &params);
    recordNoticePosAndNotifyLinkedActorsIfNearHome(&target->mPosition);
}

// NON_MATCHING: the compiler merges the three translation component stores into a paired store.
void LandHumEnemyNormal::updateChildTarget() {
    if (isCurrentChild("浮遊物発見")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mNoticeTargetLink, &accessor);
        if (accessor.hasProc()) {
            const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
            getCurrentChild()->setDynamicParam(pos, "TargetPos");
        }
        return;
    }

    EnemyNormal::updateChildTarget();
}

void LandHumEnemyNormal::getNextStateOnChildEnd(NextState& out) {
    if (isCurrentChild("浮遊物発見"))
        out.state = 1;
    else if (isCurrentChild("危険回避"))
        out.state = 1;
    else
        EnemyNormal::getNextStateOnChildEnd(out);
}

void LandHumEnemyNormal::getNextStateOnChildChangeable(NextState& out) {
    if (isCurrentChild("浮遊物発見") && !mNoticeTargetLink.hasProcInCalcState()) {
        out.state = 1;
        return;
    }
    EnemyNormal::getNextStateOnChildChangeable(out);
}

// NON_MATCHING: the compiler tests the notice type range as a masked equality test instead of a
// range comparison; the logic is identical.
void LandHumEnemyNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    const s32 type = getNoticeType(notice_type);

    if (isCurrentChild("危険回避")) {
        out.state = -1;
        return;
    }

    if (isCurrentChild("脅威感知")) {
        if (type == 9)
            out.state = -1;
        else
            EnemyNormal::getNoticeResponse(out, notice_type);
        return;
    }

    if (isCurrentChild("浮遊物発見")) {
        if (type >= 4 && type <= 7)
            out.state = -1;
        else if (type == 10)
            out.state = -1;
        else if (type == 2)
            out.noticeFlags |= 0xf;
        else
            EnemyNormal::getNoticeResponse(out, notice_type);
        return;
    }

    EnemyNormal::getNoticeResponse(out, notice_type);
}

void LandHumEnemyNormal::getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) {
    if (isCurrentChild("危険回避")) {
        out.state = -1;
        return;
    }
    EnemyNormal::getNoticeResponseOnChildEnd(out, notice_type);
}

}  // namespace uking::ai
