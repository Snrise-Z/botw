#include "Game/Actor/Action/actionCreateDragonChallengeXLink.h"

#include "Game/Actor/actDragonChallengeMgr.h"

namespace uking::action {

CreateDragonChallengeXLink::CreateDragonChallengeXLink(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

CreateDragonChallengeXLink::~CreateDragonChallengeXLink() = default;

bool CreateDragonChallengeXLink::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void CreateDragonChallengeXLink::loadParams_() {
    getDynamicParam(&mXLinkHandleIndex_d, "XLinkHandleIndex");
}

bool CreateDragonChallengeXLink::oneShot_() {
    act::DragonChallengeMgr* mgr = act::DragonChallengeMgr::instance();
    if (!mgr)
        return true;

    for (s32 i = 0; i < 3; ++i) {
        if (*mXLinkHandleIndex_d == i)
            mgr->emitXLink(i);
        else
            mgr->fadeOrKillXLink(i, true);
    }

    return true;
}

}  // namespace uking::action
