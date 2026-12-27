#include "Game/Actor/Query/queryIsRest.h"
#include <evfl/Query.h>
#include "Game/Actor/NPC/actNpc.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::query {

IsRest::IsRest(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsRest::~IsRest() = default;

int IsRest::doQuery() {
    sead::FixedSafeString<64> action_path;
    if (auto* npc = sead::DynamicCast<act::NPC>(mActor)) {
        if (npc->mCurrentActionPath.isEmpty()) {
            if (mActor->getRootAi()->isChildIdx0())
                mActor->getRootAi()->getNames(&action_path);
            else
                mActor->getRootAi()->getCurrentName(&action_path, nullptr);
        } else {
            action_path = npc->mCurrentActionPath;
        }
    }

    return action_path.findIndex("/Root/Rest") != -1 ||
           action_path.findIndex("/Root/ReturnRestPos/Turn") != -1;
}

void IsRest::loadParams(const evfl::QueryArg& arg) {}

void IsRest::loadParams() {}

}  // namespace uking::query
