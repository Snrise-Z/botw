#include "Game/Actor/Action/actionSetActorNameToGameDataString.h"

#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

SetActorNameToGameDataString::SetActorNameToGameDataString(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SetActorNameToGameDataString::~SetActorNameToGameDataString() = default;

bool SetActorNameToGameDataString::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the manager pointer and the game data string parameter are held in the opposite
// callee-saved registers; every instruction, call and branch is otherwise identical. Codegen only.
bool SetActorNameToGameDataString::oneShot_() {
    const sead::SafeString& name = mGameDataStringName_d;
    return ksys::gdt::Manager::instance()->setStr(mActorName_d.cstr(), name);
}

void SetActorNameToGameDataString::loadParams_() {
    getDynamicParam(&mGameDataStringName_d, "GameDataStringName");
    getDynamicParam(&mActorName_d, "ActorName");
}

}  // namespace uking::action
