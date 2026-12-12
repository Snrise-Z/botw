#include "Game/Actor/Query/queryCheckMasterSwordState.h"
#include <evfl/Query.h>
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"

namespace uking::query {

CheckMasterSwordState::CheckMasterSwordState(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckMasterSwordState::~CheckMasterSwordState() = default;

int CheckMasterSwordState::doQuery() {
    auto* mgr = ui::PauseMenuDataMgr::instance();
    auto* master_sword = mgr->getMasterSword();
    if (!master_sword)
        return 3;

    return ui::getMasterSwordState(master_sword);
}

void CheckMasterSwordState::loadParams(const evfl::QueryArg& arg) {}

void CheckMasterSwordState::loadParams() {}

}  // namespace uking::query
