#include "Game/Actor/Action/actionSetOpenState.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"

namespace uking::action {

SetOpenState::SetOpenState(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetOpenState::~SetOpenState() = default;

bool SetOpenState::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool SetOpenState::oneShot_() {
    auto* actor = mActor;
    if (!actor)
        return false;

    if (!ksys::act::hasTag(actor, ksys::act::tags::TreasureBox))
        return false;

    auto* map_obj = actor->getMapObject();
    actor->emitBasicSigOn();
    actor->setRevivalFlagForUsed(true);
    if (map_obj) {
        map_obj->setRevivalFlagValueIf(ksys::map::ActorData::Flag::RevivalEnable, true);
        ui::uiManagerUpdateIsDungeon();
    }

    *mIsOpenTreasureBox_a = true;
    return true;
}

void SetOpenState::loadParams_() {
    getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox");
}

}  // namespace uking::action
