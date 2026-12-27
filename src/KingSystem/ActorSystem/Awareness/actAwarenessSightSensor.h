#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensorParam.h"

namespace ksys::act {

/// Only the interface is modelled here; the sight sensor owns a separate buffer of ray cast jobs.
class AwarenessSightSensor : public AwarenessSensor {
    SEAD_RTTI_OVERRIDE(AwarenessSightSensor, AwarenessSensor)
public:
    ~AwarenessSightSensor() override;

    bool getParam(AwarenessSensorParam* param) override;
    bool getUnscaledParam(AwarenessSensorParam* param) override;
    bool setParam(const AwarenessSensorParam* param) override;
    bool allocJobs(s32 capacity, sead::Heap* heap) override;
    void freeJobs() override;
    void initSensor() override;
    bool hasPendingJobs() const override;
    bool cancelPendingJobs() override;
    void detectSource(AwarenessSource* source, const sead::Vector3f& source_pos,
                      const sead::Matrix34f& sensor_mtx, const sead::Matrix34f& source_mtx,
                      const sead::Vector3f& sight_pos, const sead::Vector3f& target_pos,
                      f32 strength, bool skip_visibility_check) override;
    void processJobs() override;
    f32 getMaxRadius() const override;
    s32 calcNoticeDelay(f32 strength, f32 distance) const override;
    u8* getAlertFlags() override;
    void clearPerceivedSources() override;
};

}  // namespace ksys::act
