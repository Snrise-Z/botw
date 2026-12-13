#pragma once

#include "Game/Actor/AI/behaviorTerrorBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class HorseTerrorBehavior : public TerrorBehavior {
    SEAD_RTTI_OVERRIDE(HorseTerrorBehavior, TerrorBehavior)
public:
    explicit HorseTerrorBehavior(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x158 */ u8 _158[0x28];
};
KSYS_CHECK_SIZE_NX150(HorseTerrorBehavior, 0x180);

}  // namespace uking::behavior
