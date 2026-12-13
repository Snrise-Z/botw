#include "Game/Actor/AI/aiTargetTypeSelector.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

TargetTypeSelector::TargetTypeSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {
    mTargetId = -1;
}

TargetTypeSelector::~TargetTypeSelector() = default;

bool TargetTypeSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetTypeSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    *mIsTrgTargetChangeToPlayer_a = false;

    auto* link = uking::ai::getEnemyTargetLink(mActor);
    if (!link) {
        changeChild("対象それ以外");
        return;
    }

    if (ksys::act::isPlayerProfile(link))
        changeChild("対象プレイヤー");
    else if (ksys::act::isNPCProfile(link))
        changeChild("対象NPC");
    else if (ksys::act::isPreyOrSwarm(link) ||
             ksys::act::hasTag(link, ksys::act::tags::EnemyTarget))
        changeChild("対象獲物");
    else
        changeChild("対象それ以外");

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    mTargetId = accessor.getId();
}

void TargetTypeSelector::calc_() {
    *mIsTrgTargetChangeToPlayer_a = false;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        auto* actor = mActor;
        auto* link = uking::ai::getEnemyTargetLink(actor);
        if (!link || !link->hasProc()) {
            auto& flags = actor->getActorFlags2();
            flags.reset(ksys::act::Actor::ActorFlag2::_1000000);
            flags.reset(ksys::act::Actor::ActorFlag2::_2000000);
            setFailed();
            return;
        }

        {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(link, &accessor);
            const s32 id = accessor.getId();
            if (mTargetId != id) {
                auto& flags = actor->getActorFlags2();
                flags.reset(ksys::act::Actor::ActorFlag2::_1000000);
                flags.reset(ksys::act::Actor::ActorFlag2::_2000000);
                uking::ai::setEnemyTarget(actor, link, nullptr, nullptr);
                mTargetId = id;
            }
        }

        if (ksys::act::isPlayerProfile(link)) {
            *mIsTrgTargetChangeToPlayer_a = true;
            changeChild("対象プレイヤー");
        } else if (ksys::act::isNPCProfile(link)) {
            changeChild("対象NPC");
        } else if (ksys::act::isPreyOrSwarm(link) ||
                   ksys::act::hasTag(link, ksys::act::tags::EnemyTarget)) {
            changeChild("対象獲物");
        } else {
            changeChild("対象それ以外");
        }
    } else if (child->isChangeable()) {
        auto* actor = mActor;
        auto* link = uking::ai::getEnemyTargetLink(actor);
        if (!link || !link->hasProc()) {
            auto& flags = actor->getActorFlags2();
            flags.reset(ksys::act::Actor::ActorFlag2::_1000000);
            flags.reset(ksys::act::Actor::ActorFlag2::_2000000);
            setFailed();
            return;
        }

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        const s32 id = accessor.getId();
        if (mTargetId == id)
            return;

        auto& flags = actor->getActorFlags2();
        flags.reset(ksys::act::Actor::ActorFlag2::_1000000);
        flags.reset(ksys::act::Actor::ActorFlag2::_2000000);
        uking::ai::setEnemyTarget(actor, link, nullptr, nullptr);
        mTargetId = id;

        if (ksys::act::isPlayerProfile(link)) {
            *mIsTrgTargetChangeToPlayer_a = true;
            changeChild("対象プレイヤー");
        } else if (ksys::act::isNPCProfile(link)) {
            changeChild("対象NPC");
        } else if (ksys::act::isPreyOrSwarm(link) ||
                   ksys::act::hasTag(link, ksys::act::tags::EnemyTarget)) {
            changeChild("対象獲物");
        } else {
            changeChild("対象それ以外");
        }
    }
}

void TargetTypeSelector::leave_() {
    *mIsTrgTargetChangeToPlayer_a = false;
}

void TargetTypeSelector::loadParams_() {
    getAITreeVariable(&mIsTrgTargetChangeToPlayer_a, "IsTrgTargetChangeToPlayer");
}

bool TargetTypeSelector::isFailed() const {
    if (!getCurrentChild())
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetTypeSelector::isFinished() const {
    if (!getCurrentChild())
        return true;
    return getCurrentChild()->isFinished();
}

bool TargetTypeSelector::isChangeable() const {
    if (!getCurrentChild())
        return true;
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
