#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensorParam.h"

namespace ksys::act {

AwarenessWorrySensor::~AwarenessWorrySensor() = default;

bool AwarenessWorrySensor::getParam(AwarenessSensorParam* param) {
    auto* worry = sead::DynamicCast<AwarenessWorrySensorParam>(param);
    if (!worry)
        return false;
    worry->mRadius = mRadius * getEffectiveScale();
    return true;
}

bool AwarenessWorrySensor::getUnscaledParam(AwarenessSensorParam* param) {
    auto* worry = sead::DynamicCast<AwarenessWorrySensorParam>(param);
    if (!worry)
        return false;
    worry->mRadius = mRadius;
    return true;
}

bool AwarenessWorrySensor::setParam(const AwarenessSensorParam* param) {
    const auto* worry = sead::DynamicCast<const AwarenessWorrySensorParam>(param);
    if (!worry)
        return false;
    mRadius = worry->mRadius;
    return true;
}

}  // namespace ksys::act
