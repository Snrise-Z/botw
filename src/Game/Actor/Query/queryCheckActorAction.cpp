#include "Game/Actor/Query/queryCheckActorAction.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actSchedule.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::query {

namespace {

/// Action names that all belong to the NPC's movement state machine. Each entry is replaced by the
/// next one so that the requested action can be compared against every alias in the group.
const char* sMoveActionNames[] = {
    "移動", "雨宿り地点に移動", "減速", "アンカー接近", "近傍移動", "遷移待機", "何もしない",
};

/// Action names that all belong to the NPC's arrival state machine.
const char* sArriveActionNames[] = {
    "到着",
    "雨宿り地点に到着",
    "振り返る",
    "うろつく",
};

}  // namespace

CheckActorAction::CheckActorAction(const InitArg& arg) : ksys::act::ai::Query(arg) {}

CheckActorAction::~CheckActorAction() = default;

// NON_MATCHING: codegen only — the register allocator keeps one extra value in a callee-saved
// register, so the stack frame is laid out differently (the original frame is slightly larger);
// the instruction sequence, calls, constants and control flow are otherwise identical.
int CheckActorAction::doQuery() {
    sead::FixedSafeString<64> action = mActionName;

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

    if (npc->mFlags & 0x100000) {
        if (action_path.findIndex("/遷移待機") != -1)
            action_path.replaceString("遷移待機", "到着");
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

    if (npc->mFlags & 0x80000) {
        if (action_path.findIndex("Sleep") == -1)
            return 0;
    }

    if (action.findIndex("Terror") != -1 && npc->mTerrorLevel > 0)
        return 1;

    if (action_path.findIndex(action) != -1)
        return 1;

    if (action.findIndex("移動") != -1) {
        for (s32 i = 0; i <= 5; ++i) {
            action.replaceString(sMoveActionNames[i], sMoveActionNames[i + 1]);
            if (action_path.findIndex(action) != -1)
                return 1;
        }
        return 0;
    }

    if (action.findIndex("到着") != -1) {
        for (s32 i = 0; i <= 2; ++i) {
            action.replaceString(sArriveActionNames[i], sArriveActionNames[i + 1]);
            if (action_path.findIndex(action) != -1)
                return npc->mTerrorLevel < 3;
        }
        return 0;
    }

    return 0;
}

void CheckActorAction::loadParams(const evfl::QueryArg& arg) {
    loadString(arg.param_accessor, "ActionName");
}

void CheckActorAction::loadParams() {
    getDynamicParam(&mActionName, "ActionName");
}

}  // namespace uking::query
