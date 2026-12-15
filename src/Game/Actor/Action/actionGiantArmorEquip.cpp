#include "Game/Actor/Action/actionGiantArmorEquip.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actGiantArmor.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GiantArmorEquip::GiantArmorEquip(const InitArg& arg) : BindAction(arg) {
    // The model bind flags stay cleared until the armour piece is actually equipped.
    mModelBindInfo.mBindType = 0;
}

GiantArmorEquip::~GiantArmorEquip() = default;

bool GiantArmorEquip::init_(sead::Heap* heap) {
    return BindAction::init_(heap);
}

void GiantArmorEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    BindAction::enter_(params);
}

void GiantArmorEquip::leave_() {
    BindAction::leave_();
}

void GiantArmorEquip::loadParams_() {
    BindAction::loadParams_();
}

void GiantArmorEquip::playBindAS() {}

ksys::act::Actor* GiantArmorEquip::getBindParentActor() {
    auto* armor = sead::DynamicCast<uking::act::GiantArmor>(mActor);
    if (!armor)
        return nullptr;

    return sead::DynamicCast<ksys::act::Actor>(armor->getOwnerLink().getProc(nullptr, nullptr));
}

void GiantArmorEquip::calc_() {
    BindAction::calc_();
}

}  // namespace uking::action
