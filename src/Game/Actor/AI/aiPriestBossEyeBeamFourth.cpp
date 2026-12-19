#include "Game/Actor/AI/aiPriestBossEyeBeamFourth.h"

#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PriestBossEyeBeamFourth::PriestBossEyeBeamFourth(const InitArg& arg) : PriestBossEyeBeam(arg) {}

PriestBossEyeBeamFourth::~PriestBossEyeBeamFourth() = default;

bool PriestBossEyeBeamFourth::init_(sead::Heap* heap) {
    return PriestBossEyeBeam::init_(heap);
}

void PriestBossEyeBeamFourth::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossEyeBeam::enter_(params);

    mDidStartStandEyeBeamFootAS = false;
    mIsPlayerInDamageAction = false;

    if (auto* controller = getActor()->getCharacterController()) {
        controller->setVelocity(sead::Vector3f::zero);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }
}

// NON_MATCHING: codegen only. The frame layout differs: the aim position that is passed to
// updateBeamTarget is placed at the top of the local area instead of the bottom, and the two
// temporary stack slots (the sead::SafeString temporary and the bone matrix) are shifted down by
// one slot. The instruction sequence, the calls and their order, the conditions and the stored
// values are identical to the original.
void PriestBossEyeBeamFourth::calc_() {
    if (consumeSkipCalcFlag())
        return;

    *mDestinationPos_a = getActor()->getMtx().getTranslation();

    sead::Vector3f beam_target_pos;
    updateBeamTarget(beam_target_pos);

    if (!getActor()->getCharacterController()) {
        setFailed();
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("索敵")) {
            if (auto* controller = getActor()->getCharacterController()) {
                controller->setVelocity(sead::Vector3f::zero);
                controller->setAngularVelocity(sead::Vector3f::zero);
            }

            if (!mDidStartStandEyeBeamFootAS) {
                sead::Matrix34f mtx = sead::Matrix34f::zero;
                getActor()->getBoneWorldMatrix(&mtx, "Spine_1");
                if (isTargetInAimAngle(mtx, uking::act::getPlayerPosition(),
                                       static_cast<f32>(*mSearchEndAngle_s), 180.0f)) {
                    changeToAim(beam_target_pos);
                } else {
                    setFinished();
                }
                return;
            }

            if (!mIsPlayerInDamageAction) {
                auto* var = *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a);
                if (auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(var))
                    unit->mIsEyeBeamAttackRequested = true;
            }
            setFinished();
            return;
        }

        if (isCurrentChild("照準")) {
            if (!mDidStartStandEyeBeamFootAS) {
                changeToCharge();
                return;
            }

            if (!mIsPlayerInDamageAction) {
                auto* var = *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a);
                if (auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(var))
                    unit->mIsEyeBeamAttackRequested = true;
            }
            setFinished();
            return;
        }

        if (isCurrentChild("速攻照準") || isCurrentChild("チャージ")) {
            changeToFire(beam_target_pos);
            return;
        }

        if (isCurrentChild("発射")) {
            setLookTargetPos(beam_target_pos);
            changeToWait();
            return;
        }

        if (isCurrentChild("待機")) {
            sendBeamStopMessage();
            setFinished();
        }
        return;
    }

    if (isCurrentChild("索敵")) {
        if (isPlayingStandEyeBeamFootAS()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            uking::act::PlayerInfo::getPlayerMaybe(&accessor);
            if (uking::act::PlayerBase::isDamageOrDeathActionActiveMaybe(accessor))
                mIsPlayerInDamageAction = true;
            mDidStartStandEyeBeamFootAS = true;
        }

        sead::Matrix34f mtx = sead::Matrix34f::zero;
        getActor()->getBoneWorldMatrix(&mtx, "Spine_1");
        if (isTargetInAimAngle(mtx, uking::act::getPlayerPosition(),
                               static_cast<f32>(*mSearchEndAngle_s), 180.0f) &&
            !isPlayingStandEyeBeamFootAS()) {
            if (auto* controller = getActor()->getCharacterController()) {
                controller->setVelocity(sead::Vector3f::zero);
                controller->setAngularVelocity(sead::Vector3f::zero);
            }
            changeToAim(beam_target_pos);
        }
    } else if (isCurrentChild("照準")) {
        if (isPlayingStandEyeBeamFootAS()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            uking::act::PlayerInfo::getPlayerMaybe(&accessor);
            if (uking::act::PlayerBase::isDamageOrDeathActionActiveMaybe(accessor))
                mIsPlayerInDamageAction = true;
            mDidStartStandEyeBeamFootAS = true;
        }
    }

    const bool is_search_or_aim = isCurrentChild("索敵") || isCurrentChild("照準");
    auto* action = getCurrentChild();
    if (is_search_or_aim) {
        action->setDynamicParam(beam_target_pos, "AimTargetPos");
        getCurrentChild()->setDynamicParam(uking::act::getPlayerPosition(), "TargetPos");
    } else {
        action->setDynamicParam(beam_target_pos, "TargetPos");
    }
}

bool PriestBossEyeBeamFourth::isPlayingStandEyeBeamFootAS() {
    auto* as_list = getActor()->getASList();
    if (!as_list)
        return false;

    if (as_list->getCurrentASName(0, 0) == "StandEyeBeamFoot" &&
        as_list->getSequenceValue(0, 0, ksys::as::getSlotFrame, 0) <
            as_list->getSequenceValue(0, 0, ksys::as::getSlotStartFrame, 0))
        return true;

    return false;
}

void PriestBossEyeBeamFourth::leave_() {
    PriestBossEyeBeam::leave_();
}

void PriestBossEyeBeamFourth::loadParams_() {
    PriestBossEyeBeam::loadParams_();
    getStaticParam(&mAtDirType_s, "AtDirType");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mAtType_s, "AtType");
    getStaticParam(&mAtShieldBreakPower_s, "AtShieldBreakPower");
    getStaticParam(&mAtImpact_s, "AtImpact");
    getStaticParam(&mAtPowerReduce_s, "AtPowerReduce");
    getStaticParam(&mAtPower_s, "AtPower");
    getStaticParam(&mAtDamage_s, "AtDamage");
    getStaticParam(&mSearchEndAngle_s, "SearchEndAngle");
    getAITreeVariable(&mIsArrivedAtDestination_a, "IsArrivedAtDestination");
    getAITreeVariable(&mDestinationPos_a, "DestinationPos");
    getAITreeVariable(&mFacePos_a, "FacePos");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

void PriestBossEyeBeamFourth::changeToInitialState() {
    changeToSearch(uking::act::getPlayerPosition());
}

void PriestBossEyeBeamFourth::changeToSearch(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "AimTargetPos", -1);
    params.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
    changeChild("索敵", &params);
}

void PriestBossEyeBeamFourth::changeToQuickAim(const sead::Vector3f& pos) {
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "TargetPos", -1);
    changeChild("速攻照準", &params);
}

sead::SafeString PriestBossEyeBeamFourth::getBeamName() const {
    return "FourthBeam";
}

}  // namespace uking::ai
