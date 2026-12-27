#include "Game/Actor/Action/actionGuardianMiniNeckSpinBeam.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParam.h"
#include "KingSystem/Resource/Actor/resResourceGParamList.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardianMini.h"

namespace uking::action {

GuardianMiniNeckSpinBeam::GuardianMiniNeckSpinBeam(const InitArg& arg) : BeamNeckSpin(arg) {}

GuardianMiniNeckSpinBeam::~GuardianMiniNeckSpinBeam() = default;

void GuardianMiniNeckSpinBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    BeamNeckSpin::enter_(params);
}

void GuardianMiniNeckSpinBeam::loadParams_() {
    BeamNeckSpin::loadParams_();
    getStaticParam(&mSpinNum_s, "SpinNum");
    getStaticParam(&mMaxLengthTime_s, "MaxLengthTime");
    getStaticParam(&mIsStraight_s, "IsStraight");
}

void GuardianMiniNeckSpinBeam::calc_() {
    BeamNeckSpin::calc_();
}

const sead::SafeString& GuardianMiniNeckSpinBeam::getBeamActorName() const {
    if (!mBeamActorName_s.isEmpty())
        return mBeamActorName_s;

    const auto* params = mActor->getParam()->getRes().mGParamList;
    if (params) {
        if (const auto* mini = params->getGuardianMini())
            return mini->mLineBeamName.ref();
    }
    return sead::SafeString::cEmptyString;
}

const sead::SafeString& GuardianMiniNeckSpinBeam::getBeamActorKey() const {
    if (!mBeamActorKey_s.isEmpty())
        return mBeamActorKey_s;

    const auto* params = mActor->getParam()->getRes().mGParamList;
    if (params) {
        if (const auto* mini = params->getGuardianMini())
            return mini->mBeamName.ref();
    }
    return sead::SafeString::cEmptyString;
}

s32 GuardianMiniNeckSpinBeam::getMaxLengthTime() const {
    return *mMaxLengthTime_s;
}

void GuardianMiniNeckSpinBeam::updateNeckSpin() {
    if (!sead::Mathf::equalsEpsilon(*mSpinSpeed_s, 0.0f))
        NeckSpin::updateNeckSpin();
}

}  // namespace uking::action
