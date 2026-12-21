#include "Game/Actor/AI/aiAppearFromTargetFrontAfterChase.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::ai {

AppearFromTargetFrontAfterChase::AppearFromTargetFrontAfterChase(const InitArg& arg)
    : AppearFromTarget(arg) {}

AppearFromTargetFrontAfterChase::~AppearFromTargetFrontAfterChase() = default;

void AppearFromTargetFrontAfterChase::enter_(ksys::act::ai::InlineParamPack* params) {
    AppearFromTarget::enter_(params);
}

void AppearFromTargetFrontAfterChase::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("湧出")) {
            changeToSpawnAppearChild();
            return;
        }
    }

    if (isCurrentChild("湧出準備")) {
        setChemicalPowerEnabledAndResetVoltage(getActor(), false);
        AppearFromTarget::calc_();
        return;
    }

    child = getCurrentChild();
    if (child->isChangeable() && isCurrentChild("湧出")) {
        setChemicalPowerEnabledAndResetVoltage(getActor(), false);

        const sead::Vector3f target_pos = *getEnemyTargetPos(getActor());
        child = getCurrentChild();
        child->setDynamicParam(target_pos, "TargetPos");

        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 dx = target_pos.x - actor_pos.x;
        const f32 dz = target_pos.z - actor_pos.z;
        if (sead::Mathf::sqrt(dx * dx + dz * dz) <= *mAppearDist_s)
            changeToSpawnAppearChild();
        return;
    }

    if (isCurrentChild("湧出出現")) {
        if (!(mTimer.value <= sead::Mathf::epsilon())) {
            mTimer.update();
            if (mTimer.value <= sead::Mathf::epsilon()) {
                ksys::act::enableAllAttClients(getActor());
                uking::act::restoreTgtBodyContactLayer(getActor());
                getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
                getActor()->getXLink()->mFlags |= u32(ksys::xlink::ActorEffects::Flag::Disabled);
                setChemicalPowerEnabledAndResetVoltage(getActor(), true);
            }
        }

        child = getCurrentChild();
        child->setDynamicParam(*getEnemyTargetPos(getActor()), "TargetPos");

        child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            setFinished();
        return;
    }

    AppearFromTarget::calc_();
}

void AppearFromTargetFrontAfterChase::changeToSpawnAppearChild() {
    mTimer.reset(3.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("湧出出現", &pack);
}

void AppearFromTargetFrontAfterChase::leave_() {
    ksys::act::enableAllAttClients(getActor());
    uking::act::restoreTgtBodyContactLayer(getActor());
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
    getActor()->getXLink()->mFlags |= u32(ksys::xlink::ActorEffects::Flag::Disabled);
    setChemicalPowerEnabledAndResetVoltage(getActor(), true);
    AppearFromTarget::leave_();
}

void AppearFromTargetFrontAfterChase::appearAtPos(const sead::Vector3f& pos) {
    ksys::act::disableAllAttClients(getActor());
    uking::act::setTgtBodyContactLayerSensorQueryOnly(getActor());
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    getActor()->getXLink()->mFlags &= ~u32(ksys::xlink::ActorEffects::Flag::Disabled);
    setChemicalPowerEnabledAndResetVoltage(getActor(), false);
    AppearFromTarget::appearAtPos(pos);
}

void AppearFromTargetFrontAfterChase::loadParams_() {
    AppearFromTarget::loadParams_();
    getStaticParam(&mAppearDist_s, "AppearDist");
}

}  // namespace uking::ai
