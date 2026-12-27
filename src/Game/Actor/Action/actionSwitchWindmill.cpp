#include "Game/Actor/Action/actionSwitchWindmill.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

SwitchWindmill::SwitchWindmill(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SwitchWindmill::~SwitchWindmill() = default;

bool SwitchWindmill::init_(sead::Heap* heap) {
    mRotationState.set(0.0f, 0.0f);
    return true;
}

void SwitchWindmill::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    mBoneHandle.setName(mTargetNodeName_s);
    if (auto* model = actor->getModel()) {
        actor->boneHandleStuff(&mBoneHandle, false);
        mTargetBoneKey.search(model, mTargetNodeName_s);
    }
}

void SwitchWindmill::leave_() {
    mActor->unbindBoneHandle(&mBoneHandle);
    mTargetBoneKey.remove();
}

void SwitchWindmill::loadParams_() {
    getStaticParam(&mSwRadTh_s, "SwRadTh");
    getStaticParam(&mSwRadAllowance_s, "SwRadAllowance");
    getStaticParam(&mRotAccel_s, "RotAccel");
    getStaticParam(&mMaxRotSpeed_s, "MaxRotSpeed");
    getStaticParam(&mTargetNodeName_s, "TargetNodeName");
}

void SwitchWindmill::calc_() {
    auto* actor = mActor;
    f32 wind_speed = 0.0f;
    if (auto* chemical = actor->getChemicalStuff()) {
        const sead::Vector3f wind = chemical->getWindForRotation();
        wind_speed = wind.length();
    }

    // Wind strength controls the spin-up; RotAccel only applies while coasting to a stop.
    const f32 target = wind_speed > 0.0f ? *mMaxRotSpeed_s : 0.0f;
    const f32 accel = wind_speed > 0.0f ? wind_speed : *mRotAccel_s;
    f32& speed = mRotationState.y;
    sead::Mathf::chase(&speed, target, accel * ksys::VFR::instance()->getDeltaFrame());

    if (auto* model = actor->getModel()) {
        sead::Matrix34f local_mtx = sead::Matrix34f::ident;
        sead::Vector3f scale = sead::Vector3f::ones;
        const auto& key = mTargetBoneKey.getKey();
        if (key.isValid()) {
            model->getUnits()[key.model_unit_index]->mModelUnit->getBoneLocalMatrix(
                &local_mtx, &scale, key.bone_index);
            sead::Matrix34f rotation;
            rotation.makeR(local_mtx.getBase(1) * speed);
            mBoneHandle.getMtx() = rotation;
        }
    }

    if (speed >= *mSwRadTh_s) {
        playAS("On", true, 0, 0, -1.0f);
        actor->emitBasicSigOn();
    } else if (speed <= *mSwRadTh_s - *mSwRadAllowance_s) {
        playAS("Off", true, 0, 0, -1.0f);
        actor->emitBasicSigOff();
    }
}

bool SwitchWindmill::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == 0x03000003)
        mActor->emitBasicSigOff();
    return false;
}

}  // namespace uking::action
