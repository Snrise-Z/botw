#include "Game/Actor/Action/actionRestartStageFromGameOver.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Save/SaveSystem.h"
#include "Game/Scene/gameScene.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

RestartStageFromGameOver::RestartStageFromGameOver(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

RestartStageFromGameOver::~RestartStageFromGameOver() = default;

bool RestartStageFromGameOver::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void RestartStageFromGameOver::enter_(ksys::act::ai::InlineParamPack* params) {
    // Flag the save system and keep the game data manager's retry buffer so that the retry data
    // survives the stage restart.
    if (auto* save_system = uking::SaveSystem::instance())
        save_system->mFlags1a50 |= 0x40;

    if (auto* gdt_manager = ksys::gdt::Manager::instance())
        gdt_manager->mBitFlags.set(ksys::gdt::Manager::BitFlag::KeepRetryBuffer);

    uking::setIsRestartStageFromGameOver();

    if (uking::sIsRestartStageFromGameOver) {
        if (auto* player_info = act::PlayerInfo::instance()) {
            player_info->updateLifeAfterGameOver();
            uking::restartStageAfterGameOver();
        }
    }
}

void RestartStageFromGameOver::leave_() {
    ksys::act::ai::Action::leave_();
}

void RestartStageFromGameOver::loadParams_() {}

void RestartStageFromGameOver::calc_() {
    if (isFinished() || isFailed())
        return;

    if (!uking::isGameOverRestartWithoutUnload())
        return;

    if (!ui::closeGameOverScreenIfNotOpening())
        return;

    setFinished();
    mFlags.set(Flag::Changeable);
}

}  // namespace uking::action
