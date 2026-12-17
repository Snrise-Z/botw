#include "Game/Actor/Action/actionBowArrowReload.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

BowArrowReload::BowArrowReload(const InitArg& arg) : BindAction(arg) {}

void BowArrowReload::enter_(ksys::act::ai::InlineParamPack* params) {
    BindAction::enter_(params);
    mFlags.set(Flag::Changeable);
}

void BowArrowReload::calc_() {
    BindAction::calc_();
}

void BowArrowReload::playBindAS() {
    playAS("Equiped", true, 0, 0, -1.0f);

    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(mActor)) {
        if (weapon->isParentPlayer()) {
            auto* as_list = mActor->getASList();

            f32 slow_rate;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                uking::act::PlayerInfo::getPlayerMaybe(&accessor);
                slow_rate = uking::act::PlayerBase::getBowSlowRateDiam(accessor);
            }
            as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount,
                                            slow_rate);
        }
    }
}

ksys::act::Actor* BowArrowReload::getBindParentActor() {
    if (auto* weapon = sead::DynamicCast<ksys::act::WeaponBase>(mActor))
        return weapon->getParentActor();
    return nullptr;
}

}  // namespace uking::action
