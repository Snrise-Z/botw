#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"

namespace ksys::act {

/// Only the interface is modelled here; the hearing-specific data is not decompiled yet.
class AwarenessHearingSensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessHearingSensor, AwarenessSensor)
public:
    ~AwarenessHearingSensor() override;

    bool getParam(AwarenessSensorParam* param) override;
    bool getUnscaledParam(AwarenessSensorParam* param) override;
    bool setParam(const AwarenessSensorParam* param) override;
    void detectSource(AwarenessSource* source, const sead::Vector3f& source_pos,
                      const sead::Matrix34f& sensor_mtx, const sead::Matrix34f& source_mtx,
                      const sead::Vector3f& sight_pos, const sead::Vector3f& target_pos,
                      f32 strength, bool skip_visibility_check) override;
    f32 getMaxRadius() const override;
};

}  // namespace ksys::act
