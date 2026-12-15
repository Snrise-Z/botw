#include "Game/Actor/AI/aiVehicleSelector.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

VehicleSelector::VehicleSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

VehicleSelector::~VehicleSelector() = default;

void VehicleSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = sead::DynamicCast<ksys::act::Actor>(
        uking::act::PlayerInfo::instance()->getHorseLink().getProc(nullptr, nullptr));

    if (actor) {
        ksys::act::ActorLinkConstDataAccess accessor(actor);

        if (ksys::act::hasTag(actor, ksys::act::tags::IsVehicle)) {
            changeChild("乗り物である", params);
            return;
        }
    }

    changeChild("乗り物ではない", params);
}

}  // namespace uking::ai
