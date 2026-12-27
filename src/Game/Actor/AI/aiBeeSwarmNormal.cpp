#include "Game/Actor/AI/aiBeeSwarmNormal.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

// The swarm gives notice type 1 priority over type 0.
static constexpr s32 cNoticeTypes[] = {1, 0, 2, 3, 4, 5, 6, 7, 8};

s32 BeeSwarmNormal::getNoticeType(s32 index) {
    return cNoticeTypes[index];
}

BeeSwarmNormal::BeeSwarmNormal(const InitArg& arg) : EnemyNormal(arg) {}

bool BeeSwarmNormal::init_(sead::Heap* heap) {
    if (!EnemyNormal::init_(heap))
        return false;

    mSwarm = sead::DynamicCast<act::Swarm>(mActor);
    mActor->getMtx().getTranslation(mTerritoryCenterPos);
    return true;
}

void BeeSwarmNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
    auto* swarm = mSwarm;
    if (!swarm)
        return;

    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        if (auto* unit = swarm->mUnits[i])
            unit->mSubAccRate = sead::GlobalRandom::instance()->getF32Range(0.1f, 0.2f);
    }
}

inline void BeeSwarmNormal::changeToDeath() {
    auto* actor = mActor;
    act::disableAttClientsAndTgtBodyContact(actor);
    auto& flags = actor->getActorFlags2();
    flags.reset(ksys::act::Actor::ActorFlag2::IsAlert);
    flags.reset(ksys::act::Actor::ActorFlag2::IsAware);
    flags.set(ksys::act::Actor::ActorFlag2::Alive);
    changeChild("死亡");
}

void BeeSwarmNormal::calc_() {
    if (isCurrentChild("死亡")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            mActor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                             ksys::act::BaseProc::DeleteReason::Normal);
        return;
    }

    // A swarm sent by a nest disappears instead of returning to an idle patrol.
    if (mNestMessage.mReceived && isCurrentChild("諦め")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            changeToDeath();
            return;
        }
    }

    EnemyNormal::calc_();
    if (mNestMessage.mReceived && isCurrentChild("待機"))
        changeToDeath();
}

void BeeSwarmNormal::leave_() {
    if (auto* awareness = mActor->getAwareness())
        awareness->enable();
    EnemyNormal::leave_();
}

void BeeSwarmNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

void BeeSwarmNormal::changeToWait() {
    if (auto* awareness = mActor->getAwareness())
        awareness->enable();
    EnemyNormal::changeToWait();
}

void BeeSwarmNormal::changeToGiveUp() {
    EnemyNormal::changeToGiveUp();
    if (auto* awareness = mActor->getAwareness())
        awareness->disable();
}

ksys::act::AwarenessSource*
BeeSwarmNormal::findAwarenessEntryInTerritory(ksys::act::AwarenessInstance* awareness,
                                              ksys::act::AwarenessFilter* filter) {
    while (awareness->mWorrySensor) {
        auto* source = awareness->mWorrySensor->getSourcePool().getNextSource(filter);
        if (!source)
            break;
        if (source->getNoticeLevel() == 2 && isBeeTarget(&source->getTargetLink()))
            return source;
    }
    return nullptr;
}

void BeeSwarmNormal::getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) {
    if (isCurrentChild("見失い") || isCurrentChild("諦め") || isCurrentChild("怒り")) {
        out.state = -1;
        return;
    }
    EnemyNormal::getNoticeResponseOnChildEnd(out, notice_type);
}

void BeeSwarmNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    if (isCurrentChild("見失い") || isCurrentChild("諦め") || isCurrentChild("怒り")) {
        out.state = -1;
        return;
    }

    const s32 type = getNoticeType(notice_type);
    if (type == 5) {
        out.state = -1;
        return;
    }
    if (isCurrentChild("プレイヤー発見")) {
        if (!ksys::act::isPlayerProfile(getEnemyTargetLinkOrEmpty(mActor))) {
            out.state = -1;
            return;
        }
        if (type != 1) {
            out.state = -1;
            return;
        }
        out.state = type;
        out.noticeFlags |= 0x284;
        out.flags = 2;
        return;
    }
    if (type == 1) {
        if (mNestMessage.mReceived) {
            out.state = 1;
            out.noticeFlags |= 2;
        } else {
            out.state = -1;
        }
        return;
    }
    EnemyNormal::getNoticeResponse(out, notice_type);
}

void BeeSwarmNormal::getTerritoryCenterPos(sead::Vector3f* pos) {
    *pos = mTerritoryCenterPos;
}

s32 BeeSwarmNormal::getNumNoticeTypes() {
    return std::size(cNoticeTypes);
}

bool BeeSwarmNormal::shouldIgnoreNoticeMessagesMaybe() {
    return true;
}

}  // namespace uking::ai
