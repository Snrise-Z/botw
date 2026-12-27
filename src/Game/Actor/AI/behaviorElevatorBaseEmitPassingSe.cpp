#include "Game/Actor/AI/behaviorElevatorBaseEmitPassingSe.h"

#include <math/seadVector.h>
#include "Game/Actor/Player/actIPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::behavior {

bool sElevatorPassingSeEventOnly = true;
f32 sElevatorPassingSeRadius = 1.1f;

ElevatorBaseEmitPassingSe::ElevatorBaseEmitPassingSe(const InitArg& arg) : Behavior(arg) {}

ElevatorBaseEmitPassingSe::~ElevatorBaseEmitPassingSe() = default;

bool ElevatorBaseEmitPassingSe::init_(sead::Heap* heap) {
    return true;
}

inline bool ElevatorBaseEmitPassingSe::isPlayerInside() const {
    auto* player = ksys::act::ActorSystem::instance()->getPlayerIPlayer();
    if (!player)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    player->getActorViaAccessor(&accessor);
    if (!accessor.hasProc())
        return false;

    const auto delta = accessor.getActorMtx().getTranslation() - mActor->getMtx().getTranslation();
    return sead::Vector2f(delta.x, delta.z).length() < sElevatorPassingSeRadius;
}

// NON_MATCHING: Clang carries only the result across accessor cleanup, not a separate failure
// flag, and loads the radius indirectly through the global offset table.
void ElevatorBaseEmitPassingSe::enter() {
    mPlayerInside = isPlayerInside();
}

// NON_MATCHING: The accessor failure path shares the result register, saving one register spill.
// Both the radius and the event-only flag are loaded indirectly through the global offset table.
void ElevatorBaseEmitPassingSe::calc() {
    const bool inside = isPlayerInside();
    if (mPlayerInside == inside)
        return;

    if (!sElevatorPassingSeEventOnly || ksys::evt::Manager::instance()->hasActiveEvent()) {
        ksys::xlink::xlinkSearchAndEmit(mActor, "Demo_EntranceLight_Border",
                                        ksys::xlink::SearchType::SLink, nullptr);
    }
    mPlayerInside = inside;
}

void ElevatorBaseEmitPassingSe::leave() {}

void ElevatorBaseEmitPassingSe::loadParams() {}

}  // namespace uking::behavior
