#include "Game/Actor/Action/actionGuardianMiniGuardBattleWalk.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GuardianMiniGuardBattleWalk::GuardianMiniGuardBattleWalk(const InitArg& arg)
    : BattleCloseWalk(arg) {}

// The compiler would otherwise alias the complete-object destructor to the base object
// destructor, because this destructor has no work of its own; the barrier keeps the original's
// vtable-pointer store.
GuardianMiniGuardBattleWalk::~GuardianMiniGuardBattleWalk() {
    asm("");
}

void GuardianMiniGuardBattleWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    BattleCloseWalk::enter_(params);
    changeASOnAllSlots();
}

void GuardianMiniGuardBattleWalk::changeASOnAllSlots() {
    auto* as = getActor()->getASList();
    if (!as)
        return;

    for (s32 i = 0; i < 3; ++i) {
        if (*mASSlot_s == i)
            as->playAS(mASName_s.cstr(), i, i, 0, 0);
        else
            playAS("BattleWalk", true, i, 0, -1.0);
    }
}

void GuardianMiniGuardBattleWalk::loadParams_() {
    BattleCloseWalk::loadParams_();
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
