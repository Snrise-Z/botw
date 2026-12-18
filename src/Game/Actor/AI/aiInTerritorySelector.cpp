#include "Game/Actor/AI/aiInTerritorySelector.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

InTerritorySelector::InTerritorySelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InTerritorySelector::~InTerritorySelector() = default;

bool InTerritorySelector::isFailed() const {
    return mFlags.isOn(Flag::Failed) || getCurrentChild()->isFailed();
}

bool InTerritorySelector::isFinished() const {
    return mFlags.isOn(Flag::Finished) || getCurrentChild()->isFinished();
}

void InTerritorySelector::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isInTerritory()) {
        changeChild("範囲内", params);
        return;
    }

    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(home_pos, "TargetPos", -1);
    changeChild("範囲外", &pack);
}

void InTerritorySelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void InTerritorySelector::loadParams_() {
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
}

void InTerritorySelector::calc_() {}

// NON_MATCHING: pure codegen difference. Both range checks compute the same squared horizontal
// distance, but the original branches to the shared return blocks, whereas this build inverts
// the branch layout of the first comparison and produces the result of the second comparison as
// a value instead of branching; the returned value is identical.
bool InTerritorySelector::isInTerritory() const {
    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);

    const f32 area_sq = sead::Mathf::square(*mTerritoryArea_s);

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    if (ksys::util::sqXZDistance(home_pos, actor_pos) > area_sq)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    uking::act::PlayerInfo::getPlayerMaybe(&accessor);
    if (!accessor.hasProc())
        return true;

    sead::Vector3f player_pos;
    accessor.getActorMtx().getTranslation(player_pos);
    if (ksys::util::sqXZDistance(home_pos, player_pos) > area_sq)
        return false;
    return true;
}

}  // namespace uking::ai
