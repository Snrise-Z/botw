#include "Game/Actor/Action/actionGuardianMiniGuardSideWalk.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GuardianMiniGuardSideWalk::GuardianMiniGuardSideWalk(const InitArg& arg) : TargetCircleWalk(arg) {}

GuardianMiniGuardSideWalk::~GuardianMiniGuardSideWalk() = default;

void GuardianMiniGuardSideWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    TargetCircleWalk::enter_(params);
    changeASOnAllSlots();
}

void GuardianMiniGuardSideWalk::changeASOnAllSlots() {
    auto* as = getActor()->getASList();
    if (!as)
        return;

    for (s32 i = 0; i < 3; ++i) {
        if (*mASSlot_s == i)
            as->playAS(mASName_s.cstr(), i, i, 0, 0);
        else
            playAS("SideWalk", true, i, 0, -1.0);
    }
}

void GuardianMiniGuardSideWalk::loadParams_() {
    TargetCircleWalk::loadParams_();
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

}  // namespace uking::action
