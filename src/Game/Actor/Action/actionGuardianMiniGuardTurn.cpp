#include "Game/Actor/Action/actionGuardianMiniGuardTurn.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GuardianMiniGuardTurn::GuardianMiniGuardTurn(const InitArg& arg) : Turn(arg) {}

GuardianMiniGuardTurn::~GuardianMiniGuardTurn() = default;

void GuardianMiniGuardTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    Turn::enter_(params);
    changeASOnAllSlots();
}

void GuardianMiniGuardTurn::changeASOnAllSlots() {
    auto* as = getActor()->getASList();
    if (!as)
        return;

    for (s32 i = 0; i < 3; ++i) {
        if (*mASSlot_s == i)
            as->playAS(mASName_s.cstr(), i, i, 0, 0);
        else
            playAS("Turn", true, i, 0, -1.0);
    }
}

void GuardianMiniGuardTurn::loadParams_() {
    TurnBase::loadParams_();
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
