#include "Game/Actor/AI/behaviorInterestNeckControl.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSightSensorParam.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actGlobalParameter.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"

namespace uking::behavior {

InterestNeckControl::InterestNeckControl(const InitArg& arg) : Behavior(arg) {}

InterestNeckControl::~InterestNeckControl() = default;

bool InterestNeckControl::init_(sead::Heap* heap) {
    const auto* global = ksys::act::GlobalParameter::instance();
    mIgnorePlayerTime = global->getGlobalParam()->mNPCIgnorePlayerTime.ref();
    mCancelIgnorePlayerTime = global->getGlobalParam()->mNPCCancelIgnorePlayerTime.ref();
    mIgnorePlayerTimer.reset(mIgnorePlayerTime);
    mCancelIgnorePlayerTimer.reset(-1.0f, 0.0f);
    return true;
}

void InterestNeckControl::enter() {
    mStartupFrames = 0;
    if (mOriginalSightAngle < 0.0f) {
        if (auto* awareness = mActor->getAwareness()) {
            ksys::act::AwarenessSightSensorParam param;
            auto* sensor = awareness->mSightSensor;
            // Despite the field name, the sensor returns the angle before taking its cosine.
            if (sensor && sensor->getUnscaledParam(&param))
                mOriginalSightAngle = param.mConeCos;
        }
    }
}

void InterestNeckControl::leave() {
    if (!mActor || mActor->getAiInhibitor())
        return;
    auto* object = mActor->getMapObject();
    if (!object || !object->getFlags0().isOn(ksys::map::Object::Flag0::IsRegistered))
        uking::ai::clearBoneControlLookAt(mActor);
}

void InterestNeckControl::loadParams() {
    getBool(&mIgnorePlayerByTimePass, "IgnorePlayerByTimePass");
}

}  // namespace uking::behavior
