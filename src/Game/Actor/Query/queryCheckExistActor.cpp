#include "Game/Actor/Query/queryCheckExistActor.h"

#include <evfl/Query.h>
#include <prim/seadDelegate.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actNearestActorSearch.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::query {

CheckExistActor::CheckExistActor(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckExistActor::~CheckExistActor() = default;

// NON_MATCHING: clang places the NearestActorSearch object, its result pointer and the Delegate1
// in different stack slots (the original reaches the result through the frame pointer), so the
// frame accesses and branch targets differ.
int CheckExistActor::doQuery() {
    ksys::act::BaseProc* found = nullptr;

    auto* event_mgr = ksys::evt::Manager::instance();
    if (event_mgr) {
        auto* player_link = event_mgr->getPlayerLink();
        if (player_link && player_link->getPlayer()) {
            auto* proc_mgr = ksys::act::BaseProcMgr::instance();
            if (proc_mgr) {
                ksys::act::NearestActorSearch search("", player_link->getPlayer(), &found,
                                                     sead::Vector3f::zero);
                sead::Delegate1<ksys::act::NearestActorSearch, ksys::act::BaseProc*> delegate(
                    &search, &ksys::act::NearestActorSearch::search);
                proc_mgr->forEachProc(mActorName, delegate, ksys::act::BaseProcMgr::ProcFilters{});
            }
        }
    }

    if (found == nullptr) {
        if (*mIsCheckEquipStand && uking::act::isActorNameInEquipStandSlots(mActorName))
            return 0;
        return 1;
    }

    if (*mIsCheckLife) {
        if (s32* life = static_cast<ksys::act::Actor*>(found)->getLife()) {
            if (*life < 1)
                return 1;
        }
    }

    return 0;
}

void CheckExistActor::loadParams(const evfl::QueryArg& arg) {
    loadBool(arg.param_accessor, "IsCheckEquipStand");
    loadBool(arg.param_accessor, "IsCheckLife");
    loadString(arg.param_accessor, "ActorName");
}

void CheckExistActor::loadParams() {
    getDynamicParam(&mIsCheckEquipStand, "IsCheckEquipStand");
    getDynamicParam(&mIsCheckLife, "IsCheckLife");
    getDynamicParam(&mActorName, "ActorName");
}

}  // namespace uking::query
