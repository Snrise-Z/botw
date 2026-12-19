#include "Game/Actor/Action/actionAttackPartBind.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

AttackPartBind::AttackPartBind(const InitArg& arg) : Attack(arg), mController(this) {}

AttackPartBind::~AttackPartBind() = default;

void AttackPartBind::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* controller = sead::DynamicCast<AttackPartBindASController>(getAttackASController()))
        controller->mASSlot = *mASSlot_s;

    Attack::enter_(params);
}

void AttackPartBind::leave_() {
    Attack::leave_();
}

void AttackPartBind::loadParams_() {
    Attack::loadParams_();
    getStaticParam(&mASSlot_s, "ASSlot");
}

void AttackPartBind::calc_() {
    Attack::calc_();
}

void AttackPartBind::playAttackAS() {
    auto* as_list = mActor->getASList();
    if (!as_list)
        return;

    mCurrentASName = as_list->getCurrentASName(0, 0);
    playAS(mASName_s.cstr(), false, *mASSlot_s, 0, -1.0f);
}

bool AttackPartBind::isAttackASFinished() {
    return isFinishedAS(*mASSlot_s, 0);
}

}  // namespace uking::action
