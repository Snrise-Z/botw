#include "Game/Actor/Action/actionGanonBoneControl.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::action {

GanonBoneControl::GanonBoneControl(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GanonBoneControl::~GanonBoneControl() = default;

bool GanonBoneControl::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool GanonBoneControl::oneShot_() {
    act::resumeBoneControl(mActor);
    const auto& pos = act::getPlayerPosition();
    ai::setBoneControlLookAtPos(mActor, pos);
    if (*mIsBattleModeOn_d)
        ai::setBoneControlLookAtPosWithFlags(mActor, pos, true, true);
    return true;
}

void GanonBoneControl::loadParams_() {
    getDynamicParam(&mIsBattleModeOn_d, "IsBattleModeOn");
}

}  // namespace uking::action
