#include "Game/Actor/Action/actionStopForLimitedTime.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

StopForLimitedTime::StopForLimitedTime(const InitArg& arg) : ksys::act::ai::Action(arg) {}

StopForLimitedTime::~StopForLimitedTime() = default;

bool StopForLimitedTime::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void StopForLimitedTime::enter_(ksys::act::ai::InlineParamPack* params) {
    mElapsedTime = 0;

    if (auto* body = mActor->getMainBody())
        body->changePositionAndRotation(mActor->getMtx());

    if (mASKeyName_s.isEmpty())
        return;

    playAS(mASKeyName_s.cstr(), false, 0, 0, -1.0f);
}

bool StopForLimitedTime::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!ksys::act::ai::ActionBase::reenter_(other, true))
        return false;

    auto* other_action =
        static_cast<StopForLimitedTime*>(sead::DynamicCast<ksys::act::ai::Action>(other));
    if (!other_action)
        return false;

    mElapsedTime = other_action->mElapsedTime;
    return true;
}

void StopForLimitedTime::leave_() {
    ksys::act::ai::Action::leave_();
}

void StopForLimitedTime::loadParams_() {
    getStaticParam(&mKeepActRotation_s, "KeepActRotation");
    getStaticParam(&mEnableStaticCompoundRotate_s, "EnableStaticCompoundRotate");
    getStaticParam(&mIsSetEndByTime_s, "IsSetEndByTime");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

// NON_MATCHING: the compiler loads the frame-rate manager after the current-core lookup instead
// of before it; the delta value, the chase result, the matrix handling and the body update are
// identical.
void StopForLimitedTime::calc_() {
    auto* actor = mActor;
    auto* stop_time = mDynStopTime_d;
    const u32 core = sead::CoreInfo::getCurrentCoreId();
    const f32 delta = ksys::VFR::instance()->getDeltaFrame(core < ksys::NumCores ? core : 0);

    if (sead::Mathf::chase(&mElapsedTime, *stop_time, delta)) {
        mFlags.set(Flag::Changeable);
        if (*mIsSetEndByTime_s)
            setFinished();
    }

    sead::Matrix34f mtx;
    if (*mKeepActRotation_s)
        mtx = actor->getMtx();
    else
        actor->getHomeMtx(&mtx);

    sead::Matrix34f stop_mtx;
    stop_mtx.makeT(*mDynStopPos_d);

    if (auto* body = actor->getMainBody()) {
        if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr()) {
            if (*mEnableStaticCompoundRotate_s)
                stop_mtx = sc_mgr->getTransformedMatrix(actor->getFieldBodyGroup(), stop_mtx);
        }

        mtx.setTranslation(stop_mtx.getTranslation());
        body->changePositionAndRotation(mtx);
    }
}

}  // namespace uking::action
