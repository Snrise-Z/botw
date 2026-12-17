#include "Game/Actor/Action/actionEventMiniGameTimerWrite.h"

#include "Game/EventMgrMiniGame.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

EventMiniGameTimerWrite::EventMiniGameTimerWrite(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventMiniGameTimerWrite::~EventMiniGameTimerWrite() = default;

bool EventMiniGameTimerWrite::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventMiniGameTimerWrite::loadParams_() {
    getDynamicParam(&mGameDataIntNameMintues_d, "GameDataIntNameMintues");
    getDynamicParam(&mGameDataIntNameSeconds_d, "GameDataIntNameSeconds");
    getDynamicParam(&mGameDataIntNameMiliseconds_d, "GameDataIntNameMiliseconds");
}

bool EventMiniGameTimerWrite::oneShot_() {
    auto* mini_game = EventMgrMiniGame::instance();
    if (!mini_game) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return false;
    }

    auto* gdt_mgr = ksys::gdt::Manager::instance();
    if (!gdt_mgr) {
        setFailed();
        mFlags.set(Flag::Changeable);
        return false;
    }

    const s16 minutes = mini_game->getTimerMs() / 60000;
    const s32 seconds = mini_game->getTimerMs() / 1000 % 60;
    const s32 miliseconds = mini_game->getTimerMs() % 1000 / 10;

    gdt_mgr->setS32(minutes, mGameDataIntNameMintues_d);
    gdt_mgr->setS32(seconds, mGameDataIntNameSeconds_d);
    gdt_mgr->setS32(miliseconds, mGameDataIntNameMiliseconds_d);
    return true;
}

}  // namespace uking::action
