#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class PlayASWithBurnState : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(PlayASWithBurnState, ksys::act::ai::Behavior)
public:
    explicit PlayASWithBurnState(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x48];
};
KSYS_CHECK_SIZE_NX150(PlayASWithBurnState, 0x70);

}  // namespace uking::behavior
