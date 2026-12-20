#include "Game/Actor/AI/aiRemainElectricCannonRoot.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/GameData/gdtManager.h"

namespace uking::ai {

RemainElectricCannonRoot::RemainElectricCannonRoot(const InitArg& arg) : LargeCannonRoot(arg) {}

RemainElectricCannonRoot::~RemainElectricCannonRoot() = default;

bool RemainElectricCannonRoot::init_(sead::Heap* heap) {
    return LargeCannonRoot::init_(heap);
}

void RemainElectricCannonRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    LargeCannonRoot::enter_(params);
}

void RemainElectricCannonRoot::calc_() {
    LargeCannonRoot::calc_();
}

void RemainElectricCannonRoot::leave_() {
    LargeCannonRoot::leave_();
}

void RemainElectricCannonRoot::loadParams_() {
    LargeCannonRoot::loadParams_();
    getStaticParam(&mSearchMaxDistLoiter_s, "SearchMaxDistLoiter");
}

bool RemainElectricCannonRoot::isPlayerInAttackRange() {
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        if (uking::act::PlayerBase::isIndoorsMaybe(accessor))
            return false;
    }

    // The cannon only fires at players that are below it.
    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    const sead::Vector3f& cannon_pos = mActor->getMtx().getTranslation();
    if (player_pos.y - cannon_pos.y > 0.0f)
        return false;

    return LargeCannonRoot::isPlayerInAttackRange();
}

f32 RemainElectricCannonRoot::getSearchMaxDist() {
    bool is_battle = false;
    if (auto* mgr = ksys::gdt::Manager::instance())
        mgr->getParam().get().getBool(&is_battle, "Electric_Relic_Battle");

    if (is_battle)
        return *mSearchMaxDist_s;

    return *mSearchMaxDistLoiter_s;
}

}  // namespace uking::ai
