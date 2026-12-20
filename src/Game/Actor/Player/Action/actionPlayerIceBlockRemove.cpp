#include "Game/Actor/Player/Action/actionPlayerIceBlockRemove.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

namespace uking::action {

PlayerIceBlockRemove::PlayerIceBlockRemove(const InitArg& arg) : PlayerAction(arg) {}

PlayerIceBlockRemove::~PlayerIceBlockRemove() = default;

// NON_MATCHING: pure codegen. The compiler merges the two consecutive mStateFlags ORs into one OR
// with the combined mask, replacing the original's two load/OR/store sequences with a single one,
// so the prologue is three instructions shorter; the calls and the loop over the actors are
// identical.
void PlayerIceBlockRemove::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mStateFlags |= 0x1;
    player->mStateFlags |= 0x20;

    auto* proc_mgr = ksys::act::BaseProcMgr::instance();
    const auto filters = ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                         ksys::act::BaseProcMgr::ProcFilter::DeletedOrDeleting |
                         ksys::act::BaseProcMgr::ProcFilter::Initializing |
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck;

    auto* cs = proc_mgr->lockProcMap();
    for (auto* proc = proc_mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
         proc = proc_mgr->getNextProc(cs, proc, filters)) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;

        if (actor->getName() == "IceBlock") {
            ksys::act::BaseProcLink link;
            link.acquire(proc, false);

            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&link, &accessor);
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        }
    }
    proc_mgr->unlockProcMap();
}

void PlayerIceBlockRemove::calc_() {
    static_cast<uking::act::Player*>(mActor)->actionCommon();
    setFinished();
}

void PlayerIceBlockRemove::leave_() {}

bool PlayerIceBlockRemove::isChangeable() const {
    return false;
}

}  // namespace uking::action
