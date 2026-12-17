#include "Game/Actor/AI/aiDomesticNormal.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

DomesticNormal::DomesticNormal(const InitArg& arg) : PreyNormal(arg) {}

DomesticNormal::~DomesticNormal() = default;

bool DomesticNormal::init_(sead::Heap* heap) {
    return PreyNormal::init_(heap);
}

void DomesticNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    PreyNormal::enter_(params);
}

void DomesticNormal::leave_() {
    PreyNormal::leave_();
}

// NON_MATCHING: pure codegen differences. The compiler keeps the loaded rail pointer in a
// callee-saved register instead of reloading the member, and copies the rail point vector in a
// different order. The control flow, the calls and every stored value are identical.
bool DomesticNormal::findRailTargetPos() {
    mRail = mActor->getRail(*mDomesticAnimalRailName_a);
    if (!mRail) {
        if (auto* map_object = mActor->getMapObject()) {
            if (map_object->getRails() != nullptr)
                mRail = static_cast<ksys::map::Rail**>(map_object->getRails())[0];
        }

        if (!mRail) {
            if (!ksys::act::getAnchorPos(&mRailTargetPos, nullptr, mActor,
                                         *mDomesticAnimalRailName_a)) {
                mActor->getHomePos(&mRailTargetPos);
            }
            return true;
        }
    }

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    mRailTargetPos = mRail->getPointTranslate(mRail->getNearestPointIndex(actor_pos));
    return true;
}

// NON_MATCHING: pure codegen differences. The floating-point comparisons are emitted with
// ordered NaN semantics instead of the original's unordered-aware forms, and the compiler
// schedules a few instructions differently. Every branch condition, call and stored value is
// identical for non-NaN input.
void DomesticNormal::calc_() {
    if (!mRailTargetPosInitialized) {
        findRailTargetPos();
        mRailTargetPosInitialized = true;
    }

    auto* child = getCurrentChild();
    if (!child)
        return;

    if (child->isFinished() || child->isFailed()) {
        if (!isInReactionChild()) {
            if (isCurrentChild("帰還")) {
                if (!child->isFailed()) {
                    tryChangeToRoamImpl();
                    return;
                }

                ++mReturnChildFailCount;
                if (mReturnChildFailCount < *mNumFailPathHomeFadeout_s) {
                    changeToReturnChild();
                    return;
                }

                setThreeActorFlagBits(this, false, false, true);
                changeChild("最後の手段", nullptr);
                return;
            }

            if (isCurrentChild("よろけ")) {
                tryChangeToRoamImpl();
                return;
            }
        } else {
            const f32 wait =
                *mWaitFramesAfterRunMin_s + static_cast<f32>(*mWaitFramesAfterRunMax_s) *
                                                sead::GlobalRandom::instance()->getF32();
            mWaitTimer.value = wait;
            mWaitTimer.previous_value = wait;
        }
    }

    PreyNormal::calc_();

    if (isInReactionChild())
        return;

    f32 angle = 0.0f;

    if (!isCurrentChild("よろけ")) {
        const sead::SafeString& as_name = mActor->getASList()->getCurrentASName(0, 0);
        if (as_name == "Wait") {
            if (getAngleToChargingPlayerBodyHit(this, &angle)) {
                mActor->getASList()->setObjectValue(11, 0, angle);
                setThreeActorFlagBits(this, false, false, true);
                changeChild("よろけ", nullptr);
            }
        }
    }

    if (mWaitTimer.value > sead::Mathf::epsilon()) {
        mWaitTimer.update();
        return;
    }

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    if (isCurrentChild("帰還"))
        return;

    const f32 dx = actor_pos.x - mRailTargetPos.x;
    const f32 dz = actor_pos.z - mRailTargetPos.z;
    const f32 dist_sq = dx * dx + dz * dz;
    if (dist_sq >= (*mDistHomePosFadeout_s) * (*mDistHomePosFadeout_s)) {
        setThreeActorFlagBits(this, false, false, true);
        changeChild("最後の手段", nullptr);
        return;
    }

    if (dist_sq < (*mDistUntilReturnToHomePos_s) * (*mDistUntilReturnToHomePos_s))
        return;

    changeToReturnChild();
}

void DomesticNormal::changeToReturnChild() {
    findRailTargetPos();

    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f target = mRailTargetPos;
    target.x += sead::GlobalRandom::instance()->getF32() * 10.0f - 5.0f;
    target.z += sead::GlobalRandom::instance()->getF32() * 10.0f - 5.0f;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("帰還", &pack);
}

bool DomesticNormal::isInReactionChild() {
    return isCurrentChild("逃走") || isCurrentChild("ダメージ逃走") || isCurrentChild("気づき") ||
           isCurrentChild("ふり向き") || isCurrentChild("興味対象発見") ||
           isCurrentChild("ターゲット通知") || isCurrentChild("最後の手段");
}

void DomesticNormal::loadParams_() {
    PreyNormal::loadParams_();
    getStaticParam(&mWaitFramesAfterRunMax_s, "WaitFramesAfterRunMax");
    getStaticParam(&mNumFailPathHomeFadeout_s, "NumFailPathHomeFadeout");
    getStaticParam(&mDistUntilReturnToHomePos_s, "DistUntilReturnToHomePos");
    getStaticParam(&mWaitFramesAfterRunMin_s, "WaitFramesAfterRunMin");
    getStaticParam(&mStaggerVelocityThreshold_s, "StaggerVelocityThreshold");
    getStaticParam(&mDistHomePosFadeout_s, "DistHomePosFadeout");
    getAITreeVariable(&mDomesticAnimalRailName_a, "DomesticAnimalRailName");
}

}  // namespace uking::ai
