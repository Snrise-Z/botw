#include "Game/Actor/Query/queryIsEquippedWithLowerBody.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::query {

IsEquippedWithLowerBody::IsEquippedWithLowerBody(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsEquippedWithLowerBody::~IsEquippedWithLowerBody() = default;

// NON_MATCHING: codegen only — clang folds the final flag test into a bit-extraction that
// produces the result directly, whereas the original keeps a conditional branch into separate
// true/false return blocks. The tested flag and the result are the same.
int IsEquippedWithLowerBody::doQuery() {
    auto* info = act::PlayerInfo::instance();
    if (!info)
        return 1;

    auto* player = info->getPlayer();
    if (!player)
        return 1;

    if (player->mPlayerFlags & 0x80)
        return 1;
    return 0;
}

void IsEquippedWithLowerBody::loadParams(const evfl::QueryArg& arg) {}

void IsEquippedWithLowerBody::loadParams() {}

}  // namespace uking::query
