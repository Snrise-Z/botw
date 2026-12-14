#include "Game/Actor/Action/actionGuardianMiniGuardNavMeshWalk.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

GuardianMiniGuardNavMeshWalk::GuardianMiniGuardNavMeshWalk(const InitArg& arg) : NavMeshWalk(arg) {}

GuardianMiniGuardNavMeshWalk::~GuardianMiniGuardNavMeshWalk() = default;

void GuardianMiniGuardNavMeshWalk::loadParams_() {
    NavMeshMoveBase::loadParams_();
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

void GuardianMiniGuardNavMeshWalk::playMoveAS() {
    NavMeshWalk::playMoveAS();

    auto* as = getActor()->getASList();
    if (!as)
        return;

    for (s32 i = 0; i < 3; ++i) {
        if (*mASSlot_s == i)
            as->playAS(mASName_s.cstr(), i, i, 0, 0);
        else
            playAS("Walk", true, i, 0, -1.0);
    }
}

}  // namespace uking::action
