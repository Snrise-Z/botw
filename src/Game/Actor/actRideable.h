#pragma once

#include "Game/Actor/actRideableBase.h"

namespace uking::act {

/// A rideable actor (e.g. a horse) that can be mounted by another actor.
class Rideable : public RideableBase {
    SEAD_RTTI_OVERRIDE(Rideable, RideableBase)
public:
    ~Rideable() override;

    void init() override;
    void calc() override;
    void updatePositionMaybe() override;
    void updateAS() override;
    void handleMessage(const ksys::Message& message) override;
    void setAirTimeThreshold() override;

    virtual void m17();
    virtual void getGearTopInterval();
    virtual void getGearTopChargeNum();
    virtual void setExtraChargeNum();
    virtual void getExtraChargeNum();
    virtual void setRideState(u64 state);
};

}  // namespace uking::act
