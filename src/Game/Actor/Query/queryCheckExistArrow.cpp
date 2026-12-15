#include "Game/Actor/Query/queryCheckExistArrow.h"

#include <evfl/Query.h>
#include <prim/seadDelegate.h>

#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actNearestActorSearch.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Event/evtManager.h"

namespace uking::query {

CheckExistArrow::CheckExistArrow(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckExistArrow::~CheckExistArrow() = default;

// NON_MATCHING: clang places the NearestActorSearch object, its result pointer and the Delegate1
// in different stack slots (the original reaches the result through the frame pointer); the arrows
// searched for are identical.
int CheckExistArrow::doQuery() {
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
                const ksys::act::BaseProcMgr::ProcFilters no_filters{};

                proc_mgr->forEachProc("NormalArrow", delegate, no_filters);
                if (found)
                    return 0;
                proc_mgr->forEachProc("FireArrow", delegate, no_filters);
                if (found)
                    return 0;
                proc_mgr->forEachProc("IceArrow", delegate, no_filters);
                if (found)
                    return 0;
                proc_mgr->forEachProc("ElectricArrow", delegate, no_filters);
                if (found)
                    return 0;
                proc_mgr->forEachProc("BombArrow_A", delegate, no_filters);
                if (found)
                    return 0;
                proc_mgr->forEachProc("AncientArrow", delegate, no_filters);

                return found == nullptr;
            }
        }
    }

    return 1;
}

void CheckExistArrow::loadParams(const evfl::QueryArg& arg) {}

void CheckExistArrow::loadParams() {}

}  // namespace uking::query
