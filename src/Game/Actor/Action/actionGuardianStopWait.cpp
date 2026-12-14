#include "Game/Actor/Action/actionGuardianStopWait.h"

#include "Game/Actor/actGuardian.h"

namespace uking::action {

GuardianStopWait::GuardianStopWait(const InitArg& arg) : GuardianActionBase(arg) {}

GuardianStopWait::~GuardianStopWait() = default;

bool GuardianStopWait::init_(sead::Heap* heap) {
    return GuardianActionBase::init_(heap);
}

void GuardianStopWait::enter_(ksys::act::ai::InlineParamPack* params) {
    GuardianActionBase::enter_(params);

    auto* guardian = getGuardianActor();
    if (!guardian)
        return;

    guardian->setMode(1);
}

void GuardianStopWait::leave_() {
    GuardianActionBase::leave_();

    auto* guardian = getGuardianActor();
    if (!guardian)
        return;

    guardian->setMode(0);
}

void GuardianStopWait::calc_() {
    GuardianActionBase::calc_();

    auto* guardian = getGuardianActor();
    if (!guardian) {
        setFailed();
        return;
    }

    if (*mDynStopTime_d <= guardian->mModeTimer)
        setFinished();
}

void GuardianStopWait::calcMoveDir(uking::act::Guardian::MoveCtl* move,
                                   uking::act::Guardian* guardian) {
    const sead::Vector3f stop_pos = *mDynStopPos_d;
    const sead::Vector3f pos = getActor()->getMtx().getTranslation();
    sead::Vector3f dir = stop_pos - pos;
    const f32 dist = dir.length();
    if (dist > 0.0f)
        dir *= 1.0f / dist;

    move->mDir = dir;
    move->mDir2 = dir;
    move->mDist = *mSpeed_s < dist ? *mSpeed_s : dist;
}

void GuardianStopWait::loadParams_() {
    GuardianActionBase::loadParams_();
    getStaticParam(&mSpeed_s, "Speed");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

}  // namespace uking::action
