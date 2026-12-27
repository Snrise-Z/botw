#include "Game/Actor/Action/actionSimpleLineBeam.h"

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actAttackInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actLineBeam.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

SimpleLineBeam::SimpleLineBeam(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SimpleLineBeam::~SimpleLineBeam() = default;

bool SimpleLineBeam::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SimpleLineBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void SimpleLineBeam::leave_() {
    if (auto* beam = sead::DynamicCast<act::LineBeam>(mActor))
        beam->fadeLinks();
    act::removeAtkBodyFromWorldByName(mActor, "Beam");
}

// NON_MATCHING: the original saves the address of mType_s across the first parameter lookup.
// This build computes it at the second lookup, saving one register and reducing the stack frame.
void SimpleLineBeam::loadParams_() {
    getStaticParam(&mIsGuarantee_s, "IsGuarantee");
    getStaticParam(&mType_s, "Type");
    getStaticParam(&mIsGuardPierces_s, "IsGuardPierces");
    getStaticParam(&mIsSetAtIgnoreObstacle_s, "IsSetAtIgnoreObstacle");
}

void SimpleLineBeam::calc_() {
    if (isFinished() || isFailed())
        return;

    if (!(mTimer.value <= sead::Mathf::epsilon())) {
        mTimer.update();
        if (mTimer.value <= sead::Mathf::epsilon())
            act::activateAtkSensorBodyByName(mActor, "Beam");
    }

    if (!act::hasAttackInfo(mActor))
        return;

    const s32 count = act::getNumAttackInfo(mActor);
    for (s32 i = 0; i < count; ++i) {
        auto* info = act::getAttackInfo(mActor, i);
        if (info && ksys::act::isPlayerProfile(&info->mProcLink)) {
            mTimer.reset(10.0f);
            return;
        }
    }
}

}  // namespace uking::action
