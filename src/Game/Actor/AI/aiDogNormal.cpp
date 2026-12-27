#include "Game/Actor/AI/aiDogNormal.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

DogNormal::DogNormal(const InitArg& arg) : DomesticNormal(arg) {}

DogNormal::~DogNormal() = default;

bool DogNormal::init_(sead::Heap* heap) {
    return DomesticNormal::init_(heap);
}

void DogNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    DomesticNormal::enter_(params);
    mFriendTickTimer.value = *mFriendTickRate_s;
    mFriendTickTimer.previous_value = mFriendTickTimer.value;
}

// NON_MATCHING: the original spills and reloads the bit index after changeChild, whereas the
// compiler folds the shift into the constant mask for bit 4.
void DogNormal::changeToBefriend() {
    setThreeActorFlagBits(this, false, false, false);
    ksys::act::ai::InlineParamPack pack;
    pack.addActor(act::PlayerInfo::getSomeProcLink(), "TargetActor", -1);
    pack.addFloat(0.0f, "DistanceKept", -1);
    changeChild("なつき", &pack);
    mFriendFlags.setBit(4);
}

bool DogNormal::isInInterruptibleChild() const {
    return !isCurrentChild("宝まで誘導") && !isCurrentChild("興味対象発見") &&
           !isCurrentChild("帰還") && !isCurrentChild("ふり向き") && !isCurrentChild("逃走") &&
           !isCurrentChild("ダメージ逃走");
}

// NON_MATCHING: the compiler pairs component loads and computes the predicted position directly
// instead of spilling and reloading a temporary vector before adding the scaled velocity.
void DogNormal::changeToTurnAroundChild(const sead::Vector3f& pos, const sead::Vector3f& velocity) {
    setThreeActorFlagBits(this, false, false, false);
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos + velocity * 20.0f, "TargetPos", -1);
    changeChild("ふり向き", &pack);
}

void DogNormal::leave_() {
    DomesticNormal::leave_();
}

void DogNormal::loadParams_() {
    DomesticNormal::loadParams_();
    getStaticParam(&mNumFriendlyFoodForLeadTreasure_s, "NumFriendlyFoodForLeadTreasure");
    getStaticParam(&mMaxFollowDist_s, "MaxFollowDist");
    getStaticParam(&mMaxFollowFriendDecayRate_s, "MaxFollowFriendDecayRate");
    getStaticParam(&mFoodFriendRate_s, "FoodFriendRate");
    getStaticParam(&mFoodFriendDist_s, "FoodFriendDist");
    getStaticParam(&mNearFriendRate_s, "NearFriendRate");
    getStaticParam(&mNearFriendDist_s, "NearFriendDist");
    getStaticParam(&mFarFriendDecayRate_s, "FarFriendDecayRate");
    getStaticParam(&mFarFriendDist_s, "FarFriendDist");
    getStaticParam(&mFarFriendFriendlyDist_s, "FarFriendFriendlyDist");
    getStaticParam(&mAttackFriendDecayRate_s, "AttackFriendDecayRate");
    getStaticParam(&mFriendTickRate_s, "FriendTickRate");
    getStaticParam(&mNoMoveFriendDecayRate_s, "NoMoveFriendDecayRate");
    getStaticParam(&mNoMoveThreshold_s, "NoMoveThreshold");
    getStaticParam(&mFramesKeepMaxFriendly_s, "FramesKeepMaxFriendly");
    getStaticParam(&mFramesStayAfterLead_s, "FramesStayAfterLead");
    getStaticParam(&mAngleTurnToPlayer_s, "AngleTurnToPlayer");
}

}  // namespace uking::ai
