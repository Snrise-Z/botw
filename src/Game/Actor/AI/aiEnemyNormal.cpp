#include "Game/Actor/AI/aiEnemyNormal.h"

#include <iterator>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "KingSystem/ActorSystem/aiRootAi.h"

namespace uking::ai {

EnemyNormal::EnemyNormal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNormal::~EnemyNormal() = default;

bool EnemyNormal::init_(sead::Heap* heap) {
    mStateFlags &= ~4u;
    mStateFlags |= 2u;
    return true;
}

void EnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void EnemyNormal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyNormal::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSoundLostTimer_s, "SoundLostTimer");
    getStaticParam(&mNoActionReactTimeMin_s, "NoActionReactTimeMin");
    getStaticParam(&mNoActionReactTimeMax_s, "NoActionReactTimeMax");
    getStaticParam(&mTerritoryArea_s, "TerritoryArea");
    getStaticParam(&mNpcTerritoryArea_s, "NpcTerritoryArea");
    getStaticParam(&mNoPlayerTerritoryArea_s, "NoPlayerTerritoryArea");
    getStaticParam(&mSpreadDist_s, "SpreadDist");
    getStaticParam(&mEnlargeAwnRatio_s, "EnlargeAwnRatio");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
    getStaticParam(&mSpeadDist2_s, "SpeadDist2");
    getStaticParam(&mHomePosRadius_s, "HomePosRadius");
    getStaticParam(&mSubsTerritoryArea_s, "SubsTerritoryArea");
    getStaticParam(&mLostExtinguishFireDist_s, "LostExtinguishFireDist");
    getStaticParam(&mShortRangeTerritoryArea_s, "ShortRangeTerritoryArea");
    getStaticParam(&mCloseRangeTerritoryArea_s, "CloseRangeTerritoryArea");
    getStaticParam(&mPressBreakObject_s, "PressBreakObject");
    getStaticParam(&mTerritoryHeight_s, "TerritoryHeight");
    getStaticParam(&mIsMindDoubtTarget_s, "IsMindDoubtTarget");
    getStaticParam(&mFortressTag_s, "FortressTag");
    getMapUnitParam(&mTerritoryArea_m, "TerritoryArea");
    getAITreeVariable(&mPlayerSoundSealRefCount_a, "PlayerSoundSealRefCount");
    getAITreeVariable(&mSealNoPlayerAwnRequestCount_a, "SealNoPlayerAwnRequestCount");
}

static constexpr s32 cNoticeTypes[] = {0, 1, 2, 3, 4, 5, 6, 7, 8};

s32 EnemyNormal::getNoticeType(s32 index) {
    return cNoticeTypes[index];
}

s32 EnemyNormal::getNumNoticeTypes() {
    return std::size(cNoticeTypes);
}

bool EnemyNormal::findNoticeTarget(TargetInfo* target, NextState& next) {
    // Let the common search handle the ordinary notice types.
    return false;
}

void EnemyNormal::onNoticeTargetSet(s32 notice_type, TargetInfo* target) {
    // Ordinary notices need no extra action after setNoticeTarget.
}

bool EnemyNormal::overrideNextState(NextState& out) {
    // Let the standard transition logic handle the proposed state.
    return false;
}

bool EnemyNormal::shouldGiveUpMaybe() {
    using ksys::act::ai::RootAiFlag2;
    if (uking::act::isBlownOffDamageType(mActor) || testRootAiFlag2(RootAiFlag2::InBattle) ||
        testRootAiFlag2(RootAiFlag2::Reacting) || testRootAiFlag2(RootAiFlag2::Guarding)) {
        return true;
    }
    return isTargetOutsideTerritory(false);
}

bool EnemyNormal::isTargetOutsideTerritory(bool target_only) {
    return isOutsideTerritory(*getEnemyTargetPos(mActor), *getEnemyTargetLinkOrEmpty(mActor),
                              target_only);
}

}  // namespace uking::ai
