#include "Game/Actor/AI/aiWizzrobeWeatherMagic.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWizzrobe.h"

namespace uking::ai {

WizzrobeWeatherMagic::WizzrobeWeatherMagic(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mTimer(getActor(), 0.0f, 0.0f) {}

WizzrobeWeatherMagic::~WizzrobeWeatherMagic() = default;

bool WizzrobeWeatherMagic::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WizzrobeWeatherMagic::enter_(ksys::act::ai::InlineParamPack*) {
    auto* base = *static_cast<uking::AITreeVariableBase**>(mWizzrobeMagicWeatherUnit_a);
    mWizzrobeMagicWeatherUnit = sead::DynamicCast<uking::WizzrobeMagicWeatherUnit>(base);

    mMagicRadius = -1.0f;
    mRiseHeight = getActor()->getMtx().getTranslation().y + *mRiseLength_s;

    changeToPrepareChild();
}

void WizzrobeWeatherMagic::leave_() {
    // If this actor's weather magic never became the active one, ask the unit to stop it.
    if (!uking::act::isWizzrobeWeatherActiveForActor(
            &uking::act::DamageInfoMgr::instance()->getWizzrobeWeatherRequest(), getActor())) {
        if (mWizzrobeMagicWeatherUnit)
            mWizzrobeMagicWeatherUnit->mRequestState =
                uking::WizzrobeMagicWeatherUnit::RequestState::Stop;
    }
}

void WizzrobeWeatherMagic::changeToPrepareChild() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f spawn_pos;
    pack.addVec3(*mTargetPos_d, "AttPos", -1);

    calcMagicSpawnPosFromASEvent(&spawn_pos);
    pack.addVec3(spawn_pos, "TargetPos", -1);

    mTimer.reset(*mTimer_s);

    if (mWizzrobeMagicWeatherUnit)
        mWizzrobeMagicWeatherUnit->mRequestState =
            uking::WizzrobeMagicWeatherUnit::RequestState::Prepare;

    changeChild("準備", &pack);
}

void WizzrobeWeatherMagic::changeToChantChild() {
    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f spawn_pos;
    pack.addVec3(*mTargetPos_d, "AttPos", -1);

    calcMagicSpawnPosFromASEvent(&spawn_pos);
    pack.addVec3(spawn_pos, "TargetPos", -1);

    changeChild("詠唱", &pack);
}

void WizzrobeWeatherMagic::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("準備"))
            changeToChantChild();
        else if (isCurrentChild("発動"))
            setFinished();
        return;
    }

    if (isCurrentChild("準備")) {
        auto* as_list = getActor()->getASList();
        if (as_list && as_list->isASFinished(0, 0)) {
            changeToChantChild();
            return;
        }
    } else if (isCurrentChild("詠唱")) {
        if (!(mTimer.getValue() <= sead::Mathf::epsilon()))
            mTimer.update();

        if (mTimer.getValue() <= sead::Mathf::epsilon()) {
            auto* as_list = getActor()->getASList();
            if (as_list && as_list->invokeSequenceCallback(
                               0x47, nullptr, 0, 0, &ksys::as::getASEventForFirstSlot, 0, true)) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*mTargetPos_d, "TargetPos", -1);
                changeChild("発動", &pack);
                return;
            }
        }
    } else if (isCurrentChild("発動")) {
        child->setDynamicParam(*mTargetPos_d, "TargetPos");

        auto* as_list = getActor()->getASList();
        ksys::as::ASEvent entry;
        if (as_list &&
            as_list->invokeSequenceCallback(0x47, &entry, 0, 0, &ksys::as::getASEventForFirstSlot,
                                            0, true) &&
            entry.mName == "ShootMagic" && mWizzrobeMagicWeatherUnit) {
            const auto* wizzrobe = getGParamList()->getWizzrobe();
            if (wizzrobe)
                uking::act::startWizzrobeWeatherMagic(mWizzrobeMagicWeatherUnit,
                                                      wizzrobe->mMagicWeatherType.ref());
        }
        return;
    } else {
        return;
    }

    child->setDynamicParam(*mTargetPos_d, "AttPos");

    sead::Vector3f spawn_pos;
    calcMagicSpawnPosFromASEvent(&spawn_pos);
    child->setDynamicParam(spawn_pos, "TargetPos");
}

// NON_MATCHING: codegen only. The compiler folds the spawn offset's zero z component into the
// matrix-vector product, merges the two equivalent directions of the constant offset into one
// shared transform, and keeps the negated x component's product as an addition where the original
// emits a subtraction. The emitted code is equivalent but shorter. The computed spawn position is
// identical.
void WizzrobeWeatherMagic::calcMagicSpawnPosFromASEvent(sead::Vector3f* out) {
    if (!out)
        return;

    *out = getActor()->getMtx().getTranslation();

    auto* as_list = getActor()->getASList();
    if (!as_list)
        return;

    ksys::as::ASEvent entry;
    if (as_list->invokeSequenceCallback(0x2f, &entry, 0, 0, &ksys::as::getASEventForSecondSlot, 0,
                                        true)) {
        mMagicRadius = -1.0f;
        if (entry.mName == "Right" || entry.mName == "Left")
            mMagicRadius = sead::Mathf::max(entry.mValue, 2.0f);
    }

    if (as_list->invokeSequenceCallback(0x2f, &entry, 0, 0, &ksys::as::getASEventForFourthSlot, 0,
                                        true)) {
        f32 scale = 1.0f;
        if (mMagicRadius > 0.0f)
            scale = sead::Mathf::clamp(
                sead::Mathf::sin(entry.mValue / mMagicRadius * sead::Mathf::pi()), 0.05f, 1.0f);

        if (entry.mName == "Right")
            out->set(-scale, scale, 0.0f);
        else if (entry.mName == "Left")
            out->set(scale, scale, 0.0f);
        else
            return;

        out->mul(getActor()->getMtx());
    } else if (as_list->invokeSequenceCallback(0x2f, &entry, 0, 0,
                                               &ksys::as::getASEventForThirdSlot, 0, true)) {
        if (entry.mName == "Right")
            out->set(-0.05f, 0.05f, 0.0f);
        else if (entry.mName == "Left")
            out->set(0.05f, 0.05f, 0.0f);
        else
            return;

        out->mul(getActor()->getMtx());
    }
}

bool WizzrobeWeatherMagic::isFinished() const {
    if (Ai::isFinished())
        return true;

    if (!isCurrentChild("発動"))
        return false;

    return getCurrentChild()->isFinished();
}

void WizzrobeWeatherMagic::loadParams_() {
    getStaticParam(&mRiseLength_s, "RiseLength");
    getStaticParam(&mTimer_s, "Timer");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

}  // namespace uking::ai
