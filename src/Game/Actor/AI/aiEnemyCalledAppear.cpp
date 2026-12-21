#include "Game/Actor/AI/aiEnemyCalledAppear.h"

#include "Game/Actor/AI/aiIsPlayerActorFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyCalledAppear::EnemyCalledAppear(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyCalledAppear::~EnemyCalledAppear() = default;

bool EnemyCalledAppear::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyCalledAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* awareness = mActor->getAwareness()) {
        awareness->setSensorScale(1.5f);
        awareness->enable();
    }

    changeToAppear();
}

void EnemyCalledAppear::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isDemoPlaying())
            setFinished();
    } else {
        child->isChangeable();
    }

    auto* actor = getActor();
    auto* awareness = actor->getAwareness();
    if (awareness) {
        IsPlayerActorFilter filter;
        if (auto* source = awareness->getSourcePool().getNextSource(&filter)) {
            setEnemyTarget(actor, &source->getTargetLink(), &source->getMtx(), nullptr);
            actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
        }
    }
}

void EnemyCalledAppear::leave_() {
    if (auto* awareness = mActor->getAwareness()) {
        awareness->setSensorScale(1.0f);
        awareness->disable();
    }
}

void EnemyCalledAppear::changeToAppear() {
    changeChild("出現", nullptr);
}

void EnemyCalledAppear::loadParams_() {}

bool EnemyCalledAppear::isDemoPlaying() {
    return false;
}

}  // namespace uking::ai
