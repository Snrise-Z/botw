#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SpeedTerror : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SpeedTerror, ksys::act::ai::Behavior)
public:
    explicit SpeedTerror(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x138];
};
KSYS_CHECK_SIZE_NX150(SpeedTerror, 0x160);

}  // namespace uking::behavior
