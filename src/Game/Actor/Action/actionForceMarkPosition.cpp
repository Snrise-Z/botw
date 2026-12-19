#include "Game/Actor/Action/actionForceMarkPosition.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiMapMarker.h"

namespace uking::action {

ForceMarkPosition::ForceMarkPosition(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForceMarkPosition::~ForceMarkPosition() = default;

bool ForceMarkPosition::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool ForceMarkPosition::oneShot_() {
    if (auto* marker = uking::ui::MapAppDataMgr::instance()->getMapPinByIdx(*mPinColorIdx_d))
        marker->forceSetVisible(false);
    return true;
}

void ForceMarkPosition::loadParams_() {
    getDynamicParam(&mPinColorIdx_d, "PinColorIdx");
}

}  // namespace uking::action
