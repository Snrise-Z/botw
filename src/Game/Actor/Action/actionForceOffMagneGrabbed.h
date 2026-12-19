#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForceOffMagneGrabbed : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForceOffMagneGrabbed, ksys::act::ai::Action)
public:
    explicit ForceOffMagneGrabbed(const InitArg& arg);
    ~ForceOffMagneGrabbed() override;

    bool init_(sead::Heap* heap) override;
    bool oneShot_() override;
    void loadParams_() override;

protected:
};

KSYS_CHECK_SIZE_NX150(ForceOffMagneGrabbed, 0x20);

}  // namespace uking::action
