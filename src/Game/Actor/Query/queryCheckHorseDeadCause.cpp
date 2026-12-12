#include "Game/Actor/Query/queryCheckHorseDeadCause.h"
#include <evfl/Query.h>
#include "KingSystem/GameData/gdtManager.h"

namespace uking::query {

CheckHorseDeadCause::CheckHorseDeadCause(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckHorseDeadCause::~CheckHorseDeadCause() = default;

// NON_MATCHING: only code generation differs: the compiler merges the two game data reads into
// a combined test, and rewrites the masked subtraction that decodes the cause as an addition.
int CheckHorseDeadCause::doQuery() {
    auto* gdm = ksys::gdt::Manager::instance();
    if (gdm == nullptr)
        return 0;

    s32 horse_index = -1;
    const bool found = gdm->getParam().get().getS32(&horse_index, "Horse_SelectedIndex");
    if (!found)
        return 0;
    if (horse_index == -1)
        return 0;

    s32 dead_cause = 0;
    const bool has_cause =
        gdm->getParam().get().getS32(&dead_cause, "DeadHorse_DeadCause", horse_index);
    if (!has_cause)
        return 0;

    // The flag packs the cause in the low half and an index in the high half.
    const u32 packed = static_cast<u32>(dead_cause);
    if ((packed & 0xffff) == 7)
        return 4;

    const u16 cause = static_cast<u16>(packed >> 16) - 1;
    if (cause > 2)
        return 0;
    return cause + 1;
}

void CheckHorseDeadCause::loadParams(const evfl::QueryArg& arg) {}

void CheckHorseDeadCause::loadParams() {}

}  // namespace uking::query
