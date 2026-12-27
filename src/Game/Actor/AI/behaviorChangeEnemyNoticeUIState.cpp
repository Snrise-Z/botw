#include "Game/Actor/AI/behaviorChangeEnemyNoticeUIState.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::behavior {

ChangeEnemyNoticeUIState::ChangeEnemyNoticeUIState(const InitArg& arg) : Behavior(arg) {}

ChangeEnemyNoticeUIState::~ChangeEnemyNoticeUIState() = default;

bool ChangeEnemyNoticeUIState::init_(sead::Heap* heap) {
    return true;
}

void ChangeEnemyNoticeUIState::enter() {
    const s32 state = *mKey == 4 ? 5 : *mKey;
    mActor->requestNoticeUIState(state, 0.0f);
}

void ChangeEnemyNoticeUIState::calc() {}

void ChangeEnemyNoticeUIState::leave() {}

void ChangeEnemyNoticeUIState::loadParams() {
    getS32(&mKey, "Key");
}

}  // namespace uking::behavior
