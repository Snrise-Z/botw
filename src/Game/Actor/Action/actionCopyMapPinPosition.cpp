#include "Game/Actor/Action/actionCopyMapPinPosition.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiMapMarker.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::action {

CopyMapPinPosition::CopyMapPinPosition(const InitArg& arg) : ksys::act::ai::Action(arg) {}

CopyMapPinPosition::~CopyMapPinPosition() = default;

bool CopyMapPinPosition::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CopyMapPinPosition::loadParams_() {
    getDynamicParam(&mPinColorIdx_d, "PinColorIdx");
    getDynamicParam(&mGameDataVec3_d, "GameDataVec3");
}

bool CopyMapPinPosition::oneShot_() {
    ui::MapMarker* pin = ui::MapAppDataMgr::instance()->getMapPinByIdx(*mPinColorIdx_d);
    ksys::gdt::Manager::instance()->setVec3f(pin->mPos, mGameDataVec3_d);
    return true;
}

}  // namespace uking::action
