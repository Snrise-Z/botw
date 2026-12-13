#include "Game/Actor/Query/queryComparePlayerFireResistantLevel.h"
#include <evfl/Query.h>
#include <math/seadMathCalcCommon.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::query {

ComparePlayerFireResistantLevel::ComparePlayerFireResistantLevel(const InitArg& arg)
    : ksys::act::ai::Query(arg) {}

ComparePlayerFireResistantLevel::~ComparePlayerFireResistantLevel() = default;

int ComparePlayerFireResistantLevel::doQuery() {
    if (!act::PlayerInfo::instance() || !act::PlayerInfo::instance()->getPlayer())
        return 0;

    return sead::Mathi::min(act::PlayerInfo::instance()->getPlayer()->getFireResistantLevel(), 4);
}

void ComparePlayerFireResistantLevel::loadParams(const evfl::QueryArg& arg) {}

void ComparePlayerFireResistantLevel::loadParams() {}

}  // namespace uking::query
