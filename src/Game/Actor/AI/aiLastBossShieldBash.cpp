#include "Game/Actor/AI/aiLastBossShieldBash.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LastBossShieldBash::LastBossShieldBash(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LastBossShieldBash::~LastBossShieldBash() = default;

bool LastBossShieldBash::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastBossShieldBash::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsAttackPatternFixed_d) {
        ksys::act::ai::InlineParamPack pack;
        sead::Vector3f target_pos = *mTargetPos_d;
        pack.addVec3(target_pos, "TargetPos", -1);
        changeChild("ジャンプ斬り", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("盾突き攻撃", &pack);
    }
}

void LastBossShieldBash::calc_() {
    auto* child = getCurrentChild();
    child->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);

    if (child->isFailed()) {
        setFailed();
        return;
    }

    if (child->isFinished()) {
        if (isCurrentChild("盾突き攻撃")) {
            bool isCutReverseActive;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                act::PlayerInfo::getPlayerMaybe(&accessor);
                isCutReverseActive = act::PlayerBase::isCutReverseActiveMaybe(accessor);
            }

            if (isCutReverseActive || child->isFinished()) {
                // The original discards the result of this check.
                child->isFinished();
                ksys::act::ai::InlineParamPack pack;
                sead::Vector3f target_pos = *mTargetPos_d;
                pack.addVec3(target_pos, "TargetPos", -1);
                changeChild("ジャンプ斬り", &pack);
            } else {
                setFinished();
            }
        } else {
            setFinished();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("盾突き攻撃")) {
            bool isCutReverseActive;
            {
                ksys::act::ActorLinkConstDataAccess accessor;
                act::PlayerInfo::getPlayerMaybe(&accessor);
                isCutReverseActive = act::PlayerBase::isCutReverseActiveMaybe(accessor);
            }

            if (isCutReverseActive) {
                ksys::act::ai::InlineParamPack pack;
                sead::Vector3f target_pos = *mTargetPos_d;
                pack.addVec3(target_pos, "TargetPos", -1);
                changeChild("ジャンプ斬り", &pack);
            }
        }
    }
}

void LastBossShieldBash::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool LastBossShieldBash::isChangeable() const {
    if (auto* child = getCurrentChild())
        return child->isChangeable();
    return false;
}

void LastBossShieldBash::loadParams_() {
    getDynamicParam(&mIsAttackPatternFixed_d, "IsAttackPatternFixed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
