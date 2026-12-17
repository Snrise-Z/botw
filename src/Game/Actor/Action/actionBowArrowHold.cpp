#include "Game/Actor/Action/actionBowArrowHold.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

BowArrowHold::BowArrowHold(const InitArg& arg) : BindAction(arg) {}

void BowArrowHold::playBindAS() {
    auto* as_list = mActor->getASList();

    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(mActor)) {
        if (weapon->isParentPlayer()) {
            as_list->setObjectStateFlag(0x42, 0x17, true, 0);
            playAS("Draw", false, 0, 0, -1.0f);

            f32 charge_rate;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                uking::act::PlayerInfo::getPlayerMaybe(&accessor);
                charge_rate = uking::act::PlayerBase::getArrowChargeRate(accessor);
            }
            as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                            charge_rate);
            return;
        }
    }

    as_list->setObjectStateFlag(0x42, 0x17, false, 0);
    playAS("Draw", false, 0, 0, -1.0f);
}

ksys::act::Actor* BowArrowHold::getBindParentActor() {
    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(mActor))
        return weapon->getParentActor();
    return nullptr;
}

}  // namespace uking::action
