#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class PartsMagneFollowRatioChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PartsMagneFollowRatioChanger, ksys::act::ai::Behavior)
public:
    explicit PartsMagneFollowRatioChanger(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x38];
};
KSYS_CHECK_SIZE_NX150(PartsMagneFollowRatioChanger, 0x60);

}  // namespace uking::behavior
