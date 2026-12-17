#include "Game/Actor/Action/actionMarkPositionFromGameData.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

MarkPositionFromGameData::MarkPositionFromGameData(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

MarkPositionFromGameData::~MarkPositionFromGameData() = default;

bool MarkPositionFromGameData::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MarkPositionFromGameData::loadParams_() {
    getDynamicParam(&mPinColorIdx_d, "PinColorIdx");
    getDynamicParam(&mGameDataVec3_d, "GameDataVec3");
}

bool MarkPositionFromGameData::oneShot_() {
    sead::Vector3f pos;
    ksys::gdt::Manager::instance()->getParam().get().getVec3f(&pos, mGameDataVec3_d);
    uking::ui::MapAppDataMgr::instance()->placeMapPinWithBeacon(pos);
    return true;
}

}  // namespace uking::action
