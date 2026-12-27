#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"

namespace ksys::act {

class AwarenessWorrySensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessWorrySensor, AwarenessSensor)
public:
    ~AwarenessWorrySensor() override;

    bool getParam(AwarenessSensorParam* param) override;
    bool getUnscaledParam(AwarenessSensorParam* param) override;
    bool setParam(const AwarenessSensorParam* param) override;
    void detectSource(AwarenessSource* source, const sead::Vector3f& source_pos,
                      const sead::Matrix34f& sensor_mtx, const sead::Matrix34f& source_mtx,
                      const sead::Vector3f& sight_pos, const sead::Vector3f& target_pos,
                      f32 strength, bool skip_visibility_check) override;
    f32 getMaxRadius() const override;

private:
    /* 0x54 */ f32 mRadius{};
};
KSYS_CHECK_SIZE_NX150(AwarenessWorrySensor, 0x58);

}  // namespace ksys::act
