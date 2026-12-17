#include "Game/Actor/Action/actionMarkPosition.h"

#include "Game/UI/uiMapAppDataMgr.h"

namespace uking::action {

MarkPosition::MarkPosition(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MarkPosition::~MarkPosition() = default;

bool MarkPosition::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MarkPosition::loadParams_() {
    getDynamicParam(&mPositionX_d, "PositionX");
    getDynamicParam(&mPositionY_d, "PositionY");
    getDynamicParam(&mPositionZ_d, "PositionZ");
}

bool MarkPosition::oneShot_() {
    auto* mgr = uking::ui::MapAppDataMgr::instance();
    const sead::Vector3f pos(*mPositionX_d, *mPositionY_d, *mPositionZ_d);
    mgr->placeMapPinWithBeacon(pos);
    return true;
}

}  // namespace uking::action
