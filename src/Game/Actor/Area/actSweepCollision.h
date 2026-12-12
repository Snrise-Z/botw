#pragma once

#include "Game/Actor/Area/actAreaActor.h"

namespace uking::act {

class SweepCollision : public AreaActor {
    SEAD_RTTI_OVERRIDE(SweepCollision, AreaActor)
public:
    explicit SweepCollision(const CreateArg& arg);
    ~SweepCollision() override;

    ksys::phys::ContactLayer getContactLayer() const override;
    void setUpContactLayers() override;

    static SweepCollision* construct(const CreateArg& arg, sead::Heap* heap);
};
KSYS_CHECK_SIZE_NX150(SweepCollision, 0x890);

}  // namespace uking::act
