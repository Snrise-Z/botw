#include "Game/Actor/Action/actionSetWanderPathIndex.h"

#include "Game/Actor/NPC/actNpc.h"

namespace uking::action {

SetWanderPathIndex::SetWanderPathIndex(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetWanderPathIndex::~SetWanderPathIndex() = default;

bool SetWanderPathIndex::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetWanderPathIndex::oneShot_() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return false;

    // NPCWander consumes this flag instead of looking for a nearby starting point.
    npc->mFlags |= act::NPC::cFlagWanderPathIndexSet;
    if (auto* rail = npc->mRailMover.getRail())
        npc->mRailMover.setRail(rail, 0.0f);
    return true;
}

void SetWanderPathIndex::loadParams_() {}

}  // namespace uking::action
