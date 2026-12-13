#include "Game/Actor/Query/queryCheckPlayerDeadCause.h"
#include <evfl/Query.h>
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"

namespace uking::query {

namespace {

/// Maps a death reason type to the cause that the query reports.
const s32 sCauseTable[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 0, 13};

}  // namespace

CheckPlayerDeadCause::CheckPlayerDeadCause(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckPlayerDeadCause::~CheckPlayerDeadCause() = default;

// NON_MATCHING: codegen only; death reason index arithmetic and comparison order differ.
int CheckPlayerDeadCause::doQuery() {
    auto* player = act::PlayerInfo::instance()->getPlayer();
    if (!player)
        return 0;

    const s32 reason = static_cast<s32>(act::getDeathReason(player));
    const s32 type = reason & 0xffff;
    const s32 source = static_cast<u32>(reason) >> 16;

    s32 cause;
    if (static_cast<u16>(reason - 1) <= 10)
        cause = sCauseTable[static_cast<s16>(reason - 1)];
    else
        cause = 0;

    if (source == 2)
        cause = type == 7 ? 6 : 9;
    if (source == 4)
        cause = 10;

    if (type == 0xc)
        return 12;
    if (type == 0xa)
        return 11;

    return cause;
}

void CheckPlayerDeadCause::loadParams(const evfl::QueryArg& arg) {}

void CheckPlayerDeadCause::loadParams() {}

}  // namespace uking::query
