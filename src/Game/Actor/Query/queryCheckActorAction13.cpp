#include "Game/Actor/Query/queryCheckActorAction13.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::query {

CheckActorAction13::CheckActorAction13(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckActorAction13::~CheckActorAction13() = default;

// NON_MATCHING: codegen only — the compiler keeps the cast NPC pointer, the temporaries for the
// SafeString arguments and the fixed string buffer in a different set of callee-saved registers and
// materialises a few of their addresses differently, so several independent computations are
// ordered differently; the logic, calls, constants and control flow are identical.
int CheckActorAction13::doQuery() {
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
        if (action_path.findIndex("/遷移待機") != -1)
            action_path.replaceString("遷移待機", "到着");
        else if (action_path.findIndex("/身体を起こす") != -1)
            action_path.replaceString("身体を起こす", "到着");
    }

    if (action_path.findIndex("Meeting") != -1) {
        if (auto* schedule = npc->getSchedule()) {
            if (schedule->mTimelineName != "Meeting") {
                action_path.replaceString("Meeting", schedule->mTimelineName);

                if (action_path.findIndex("/到着") != -1)
                    action_path.replaceString("到着", "移動");
                else if (action_path.findIndex("/振り返る") != -1)
                    action_path.replaceString("振り返る", "移動");
            }
        }
    }

    auto* schedule = npc->getSchedule();
    const bool has_current_node = schedule && !schedule->mCurrentNodeName.isEmpty();
    const s32 terror = npc->mTerrorLevel;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action1", has_current_node))
        return 0;
    if (act::actionPathHasTimelineNode(action_path, "Action1", nullptr))
        return terror < 3;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action2", has_current_node))
        return 2;
    if (act::actionPathHasTimelineNode(action_path, "Action2", nullptr))
        return terror >= 3 ? 2 : 3;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action3", has_current_node))
        return 4;
    if (act::actionPathHasTimelineNode(action_path, "Action3", nullptr))
        return terror >= 3 ? 4 : 5;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action4", has_current_node))
        return 6;
    if (act::actionPathHasTimelineNode(action_path, "Action4", nullptr))
        return terror >= 3 ? 6 : 7;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Action5", has_current_node))
        return 8;
    if (act::actionPathHasTimelineNode(action_path, "Action5", nullptr))
        return terror >= 3 ? 8 : 9;

    if (act::actionPathMatchesAnyTimelineNode(action_path, "Sleep", has_current_node))
        return 10;
    if (act::actionPathHasTimelineNode(action_path, "Sleep", nullptr))
        return terror >= 3 ? 10 : 11;

    if (action_path.findIndex("/Root/Timeline/Wander/") != -1)
        return 12;

    return 13;
}

void CheckActorAction13::loadParams(const evfl::QueryArg& arg) {}

void CheckActorAction13::loadParams() {}

}  // namespace uking::query
