#include "Game/Actor/Query/queryBranchByGameOver.h"
#include <evfl/Query.h>
#include "Game/UI/uiUtils.h"

namespace uking::query {

BranchByGameOver::BranchByGameOver(const InitArg& arg) : ksys::act::ai::Query(arg) {}

BranchByGameOver::~BranchByGameOver() = default;

// NON_MATCHING: the compiler encodes the switch's out-of-range bounds check slightly
// differently from the original; the value table and behaviour are identical.
int BranchByGameOver::doQuery() {
    switch (ui::getGameOverScreenResult()) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return 1;
    case 6:
        return 2;
    case 7:
        return 0;
    default:
        return 0;
    }
}

void BranchByGameOver::loadParams(const evfl::QueryArg& arg) {}

void BranchByGameOver::loadParams() {}

}  // namespace uking::query
