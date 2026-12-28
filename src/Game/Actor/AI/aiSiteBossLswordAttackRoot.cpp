#include "Game/Actor/AI/aiSiteBossLswordAttackRoot.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SiteBossLswordAttackRoot::SiteBossLswordAttackRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SiteBossLswordAttackRoot::~SiteBossLswordAttackRoot() = default;

bool SiteBossLswordAttackRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SiteBossLswordAttackRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void SiteBossLswordAttackRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SiteBossLswordAttackRoot::loadParams_() {
    getStaticParam(&mHighSlashRate_s, "HighSlashRate");
    getStaticParam(&mWhirlSlashRate_s, "WhirlSlashRate");
    getStaticParam(&mFireBallRate_s, "FireBallRate");
    getStaticParam(&mCrossSlashRate_s, "CrossSlashRate");
    getStaticParam(&mTornadoAttackRate_s, "TornadoAttackRate");
    getStaticParam(&mChemicalPlusHPRate_s, "ChemicalPlusHPRate");
    getStaticParam(&mIsFarDist_s, "IsFarDist");
    getStaticParam(&mPatternShiftFirstLifeRate_s, "PatternShiftFirstLifeRate");
    getStaticParam(&mReturnWaitCount_s, "ReturnWaitCount");
    getStaticParam(&mForceApproachCount_s, "ForceApproachCount");
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mIsCancelAttack_d, "IsCancelAttack");
}

void SiteBossLswordAttackRoot::changeToPreAttackStandby(const sead::Vector3f& target_pos,
                                                        bool move_side) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addBool(move_side, "IsMoveSide", -1);
    changeChild("攻撃前待機", &pack);
}

void SiteBossLswordAttackRoot::changeToStandbyChild(const sead::Vector3f& target_pos) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addBool(false, "IsResetEndTime", -1);
    changeChild("待機", &pack);
}

bool SiteBossLswordAttackRoot::isChangeable() const {
    if (isCurrentChild("待機") || isCurrentChild("攻撃前待機"))
        return true;
    return Ai::isChangeable();
}

void SiteBossLswordAttackRoot::changeToFlameVortex(const sead::Vector3f& target_pos,
                                                   const sead::Vector3f& dest_pos) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addVec3(dest_pos, "DestPos", -1);
    auto* target = getEnemyTargetLink(mActor);
    if (!target) {
        setFailed();
        return;
    }
    pack.addActor(*target, "TargetActor", -1);
    changeChild("火炎渦", &pack);
}

}  // namespace uking::ai
