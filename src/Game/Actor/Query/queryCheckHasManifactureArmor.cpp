#include "Game/Actor/Query/queryCheckHasManifactureArmor.h"
#include <evfl/Query.h>
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"

namespace uking::query {

CheckHasManifactureArmor::CheckHasManifactureArmor(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

CheckHasManifactureArmor::~CheckHasManifactureArmor() = default;

int CheckHasManifactureArmor::doQuery() {
    const s32 num = ksys::gdt::getFlag_FairyRevivalNum();
    auto* mgr = ui::PauseMenuDataMgr::instance();
    if (mgr == nullptr)
        return 0;
    return mgr->hasUpgradableArmor(num + 1);
}

void CheckHasManifactureArmor::loadParams(const evfl::QueryArg& arg) {}

void CheckHasManifactureArmor::loadParams() {}

}  // namespace uking::query
