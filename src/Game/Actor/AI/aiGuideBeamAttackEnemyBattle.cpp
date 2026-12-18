#include "Game/Actor/AI/aiGuideBeamAttackEnemyBattle.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelAccessKey.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMatrix.h>
#include <prim/seadBitUtil.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actGuardianAimBeamState.h"
#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

// NON_MATCHING: codegen only - the eft::Effect member's xlink handles are zeroed with separate
// 8-byte and 4-byte stores, whereas the original zeroes the full 16-byte handles including their
// padding; the values and all other code are identical.
GuideBeamAttackEnemyBattle::GuideBeamAttackEnemyBattle(const InitArg& arg)
    : BreathAttackEnemyBattle(arg) {}

GuideBeamAttackEnemyBattle::~GuideBeamAttackEnemyBattle() = default;

bool GuideBeamAttackEnemyBattle::init_(sead::Heap* heap) {
    return BreathAttackEnemyBattle::init_(heap);
}

void GuideBeamAttackEnemyBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    BreathAttackEnemyBattle::enter_(params);

    if (isCurrentChild("戦闘準備")) {
        if (*mIsValidGuide_s) {
            const s32 no_attack_time = getNoAttackTimeMaybe();
            // The original performs this RTTI check without using its result.
            (void)sead::DynamicCast<uking::act::Enemy>(mActor);

            mAimBeamState.init(mActor, "Target", "Laser", "", "BeamSightSearch", "BeamSightLocking",
                               "BeamSightLocked", *mFluctuationRange_s, *mFluctuationSpan_s,
                               static_cast<f32>(no_attack_time), *mTargetOffsetY_s,
                               *getEnemyTargetPos(mActor), mNodeName_s, sead::Vector3f::zero);
        }
        restartEffectXlink();
    }

    if (*mIsIgnoreSmallHit_s)
        addDamageCallback(mActor, 4, &mIgnoreSmallHitDamageCallback);
}

void GuideBeamAttackEnemyBattle::calc_() {
    BreathAttackEnemyBattle::calc_();

    if (isCurrentChild("戦闘準備")) {
        if (*mIsValidGuide_s)
            raycastBeamFromBone(*getEnemyTargetAttentionPos(mActor));
    } else if (isCurrentChild("戦闘攻撃")) {
        // The original hands a copy of the target position to the bone control.
        sead::Vector3f look_at_pos = mTargetPos;
        setBoneControlLookAtPosWithOffset(mActor, look_at_pos);
        getCurrentChild()->setDynamicParam(mTargetPos, "TargetPos");
    }
}

void GuideBeamAttackEnemyBattle::restartEffectXlink() {
    if (mAimEffectName_s.isEmpty())
        return;

    auto* event = mEffect.mELink.getEvent();
    if (event && event->getCreateId() == u32(mEffect.mELink.getCreateId())) {
        auto* user = event->getUserInstance();
        user->checkAndErrorCallInCalc(
            "HandleELink::kill(%s)",
            xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));

        user->printLogFadeOrKill(
            mEffect.mELink.getEvent(), "HandleELink::kill(%s)",
            xlink2::solveOffset<char>(mEffect.mELink.getEvent()->getAssetCallTable()->keyNamePos));
        mEffect.mELink.getEvent()->kill();
    }

    ksys::xlink::xlinkSearchAndEmit(mActor, mAimEffectName_s.cstr(), ksys::xlink::SearchType::Both,
                                    &mEffect);
}

// NON_MATCHING: codegen only - the compiler merges the test for the model and the node name into
// one combined test, keeps the actor-position fallback in line and places the bone look-up block
// after it, tests the bone key differently, copies the matrix translation component-wise instead
// of as a pair, and devirtualises the RayCastHelper::cast() call. The values that are computed
// and the control flow are identical.
void GuideBeamAttackEnemyBattle::raycastBeamFromBone(const sead::Vector3f& pos) {
    sead::Vector3f start;
    auto* model = mActor->getModel();
    if (model != nullptr && !mNodeName_s.isEmpty()) {
        const gsys::BoneAccessKey key =
            sead::BitUtil::bitCast<gsys::BoneAccessKey>(model->searchBone(mNodeName_s));
        if (key.isValid()) {
            sead::Matrix34f bone_mtx;
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(&bone_mtx,
                                                                                    key.bone_index);
            start = bone_mtx.getTranslation();
        } else {
            start = mActor->getMtx().getTranslation();
        }
    } else {
        start = mActor->getMtx().getTranslation();
    }

    sead::Vector3f end = pos + sead::Vector3f::ey * *mTargetOffsetY_s;

    uking::RayCastHelper ray(ksys::phys::GroundHit::HitAll);
    ray.enableGroundTreeObjectWaterLayers();
    ray.setStart(start);
    ray.setEnd(end);

    if (ray.cast()) {
        ray.getHitPosition(&end);
        end -= sead::Vector3f::ey * *mTargetOffsetY_s;
        mAimBeamState.update(end);
    } else {
        mAimBeamState.update(pos);
    }
}

void GuideBeamAttackEnemyBattle::leave_() {
    BreathAttackEnemyBattle::leave_();

    if (*mIsValidGuide_s)
        uking::act::fadeBeamXLinks(&mAimBeamState);

    mEffect.fadeXLink();
    removeDamageCallbackTiming(mActor, &mIgnoreSmallHitDamageCallback);
}

void GuideBeamAttackEnemyBattle::prepareAttack() {
    if (*mIsValidGuide_s)
        mAimBeamState.end("Target_End");

    mEffect.fadeXLink();
}

void GuideBeamAttackEnemyBattle::changeToAttack() {
    mTargetPos = getTargetPos();
    BreathAttackEnemyBattle::changeToAttack();
}

s32 GuideBeamAttackEnemyBattle::getNoAttackTimeMaybe() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return 100;

    return static_cast<s32>(enemy->mGlobalNoAtkTimer.value);
}

const sead::Vector3f& GuideBeamAttackEnemyBattle::getTargetPos() {
    return *getEnemyTargetPos(mActor);
}

bool GuideBeamAttackEnemyBattle::isChangeable() const {
    if (!*mIsChangeable_s)
        return false;

    return Ai::isChangeable();
}

void GuideBeamAttackEnemyBattle::loadParams_() {
    BreathAttackEnemyBattle::loadParams_();
    getStaticParam(&mFluctuationRange_s, "FluctuationRange");
    getStaticParam(&mFluctuationSpan_s, "FluctuationSpan");
    getStaticParam(&mTargetOffsetY_s, "TargetOffsetY");
    getStaticParam(&mNodeName_s, "NodeName");
    getStaticParam(&mIsValidGuide_s, "IsValidGuide");
    getStaticParam(&mIsIgnoreSmallHit_s, "IsIgnoreSmallHit");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mAimEffectName_s, "AimEffectName");
}

}  // namespace uking::ai
