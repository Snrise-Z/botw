#include "Game/Actor/Query/queryCheckActorAction14_2.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::query {

CheckActorAction14_2::CheckActorAction14_2(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckActorAction14_2::~CheckActorAction14_2() = default;

// NON_MATCHING: codegen only — the compiler assigns the temporaries and the fixed string buffer to
// a different set of callee-saved registers and schedules a few independent instructions
// differently, so the frame layout and instruction order differ; the logic, calls, constants and
// control flow are identical.
int CheckActorAction14_2::doQuery() {
    auto* npc = sead::DynamicCast<act::NPC>(mActor);
    if (!npc)
        return 0;

    sead::FixedSafeString<64> action_path;
    if (npc->mCurrentActionPath.isEmpty()) {
        if (npc->getRootAi()->isChildIdx0())
            npc->getRootAi()->getNames(&action_path);
        else
            npc->getRootAi()->getCurrentName(&action_path, nullptr);
    } else {
        action_path = npc->mCurrentActionPath;
    }

    if (npc->mFlags & 0x80000) {
        if (action_path.findIndex("Sleep") == -1)
            return 13;
    }

    if (npc->mFlags & 0x100000) {
        // The original re-runs the same pattern search in the else branch; kept to reproduce it.
        if (action_path.findIndex("/身体を起こす") != -1)
            action_path.replaceString("身体を起こす", "到着");
        else if (action_path.findIndex("/身体を起こす") != -1)
            action_path.replaceString("身体を起こす", "到着");
    }

    if (action_path.findIndex("Meeting") != -1) {
        if (auto* schedule = npc->getSchedule()) {
            if (schedule->mTimelineName != "Meeting")
                action_path.replaceString("Meeting", schedule->mTimelineName);
        }
    }

    if (action_path.findIndex("/到着") != -1)
        action_path.replaceString("到着", "移動");
    else if (action_path.findIndex("/振り返る") != -1)
        action_path.replaceString("振り返る", "移動");

    auto* schedule = npc->getSchedule();
    const bool has_current_node = schedule && !schedule->mCurrentNodeName.isEmpty();
    const s32 terror = npc->mTerrorLevel;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action6", has_current_node))
        return 0;
    if (act::actionPathHasTimelineNode(action_path, "Action6", nullptr))
        return terror < 3;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action7", has_current_node))
        return 2;
    if (act::actionPathHasTimelineNode(action_path, "Action7", nullptr))
        return terror >= 3 ? 2 : 3;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action8", has_current_node))
        return 4;
    if (act::actionPathHasTimelineNode(action_path, "Action8", nullptr))
        return terror >= 3 ? 4 : 5;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action9", has_current_node))
        return 6;
    if (act::actionPathHasTimelineNode(action_path, "Action9", nullptr))
        return terror >= 3 ? 6 : 7;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action10", has_current_node))
        return 8;
    if (act::actionPathHasTimelineNode(action_path, "Action10", nullptr))
        return terror >= 3 ? 8 : 9;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Sleep2", has_current_node))
        return 10;
    if (act::actionPathHasTimelineNode(action_path, "Sleep2", nullptr))
        return terror >= 3 ? 10 : 11;

    if (action_path.findIndex("/Root/Timeline/Wander2/") != -1)
        return 12;

    return 13;
}

void CheckActorAction14_2::loadParams(const evfl::QueryArg& arg) {}

void CheckActorAction14_2::loadParams() {}

}  // namespace uking::query
