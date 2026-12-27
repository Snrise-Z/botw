#include "Game/Actor/AI/aiTargetExistSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

TargetExistSelect::TargetExistSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetExistSelect::~TargetExistSelect() = default;

bool TargetExistSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetExistSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* target = getEnemyTargetLink(mActor);
    bool exists = target && target->hasProc();
    if (!exists) {
        auto* links = getEnemyOrNpcNoticedActorLinks(mActor);
        exists = links && !uking::act::noNoticedActorLinkHasFlags(links, 0x10);
    }
    changeChild(exists ? "いる" : "いない", params);
}

void TargetExistSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetExistSelect::loadParams_() {}

void TargetExistSelect::calc_() {}

}  // namespace uking::ai
