#include "Game/Actor/Action/actionLastBossThunderSign.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::action {

LastBossThunderSign::LastBossThunderSign(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossThunderSign::~LastBossThunderSign() = default;

bool LastBossThunderSign::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossThunderSign::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(*mSignTime_s);

    if (auto* chemical = mActor->getChemicalStuff())
        chemical->setElementNoHit(true);
}

void LastBossThunderSign::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossThunderSign::loadParams_() {
    getStaticParam(&mSignTime_s, "SignTime");
}

void LastBossThunderSign::calc_() {
    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon())
        setFinished();
}

}  // namespace uking::action
