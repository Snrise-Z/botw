#include "Game/Actor/Action/actionStorePlayerPosAndRotate.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

StorePlayerPosAndRotate::StorePlayerPosAndRotate(const InitArg& arg) : ksys::act::ai::Action(arg) {}

StorePlayerPosAndRotate::~StorePlayerPosAndRotate() = default;

bool StorePlayerPosAndRotate::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void StorePlayerPosAndRotate::loadParams_() {
    getDynamicParam(&mGameDataVec3fPlayerPos_d, "GameDataVec3fPlayerPos");
    getDynamicParam(&mGameDataFloatPlayerDirectionY_d, "GameDataFloatPlayerDirectionY");
}

// NON_MATCHING: the compiler merges two consecutive stores of the player position into one wider
// store and reorders the surrounding address computation; the stored values are identical.
bool StorePlayerPosAndRotate::oneShot_() {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return false;

    const sead::Vector3f player_pos = accessor.getActorMtx().getTranslation();
    bool stored = ksys::gdt::Manager::instance()->setVec3f(player_pos, mGameDataVec3fPlayerPos_d);

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    const f32 direction_y = sead::Mathf::atan2(mtx.m[0][2], mtx.m[2][2]);
    stored &= ksys::gdt::Manager::instance()->setF32(direction_y, mGameDataFloatPlayerDirectionY_d);
    return stored;
}

}  // namespace uking::action
