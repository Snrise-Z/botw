#include "Game/Actor/Query/queryCheckStage.h"
#include <evfl/Query.h>
#include "Game/Scene/gameStageInfo.h"

namespace uking::query {

CheckStage::CheckStage(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckStage::~CheckStage() = default;

int CheckStage::doQuery() {
    return StageInfo::isRemainsFire();
}

void CheckStage::loadParams(const evfl::QueryArg& arg) {}

void CheckStage::loadParams() {}

}  // namespace uking::query
