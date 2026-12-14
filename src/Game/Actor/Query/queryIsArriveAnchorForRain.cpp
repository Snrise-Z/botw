#include "Game/Actor/Query/queryIsArriveAnchorForRain.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::query {

IsArriveAnchorForRain::IsArriveAnchorForRain(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsArriveAnchorForRain::~IsArriveAnchorForRain() = default;

int IsArriveAnchorForRain::doQuery() {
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

    if (!npc->mIsAtRainAnchor) {
        if (action_path.findIndex("雨宿り中") == -1)
            return 0;
    }
    return 1;
}

void IsArriveAnchorForRain::loadParams(const evfl::QueryArg& arg) {}

void IsArriveAnchorForRain::loadParams() {}

}  // namespace uking::query
