#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class FootstepChanger : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(FootstepChanger, ksys::act::ai::Behavior)
public:
    explicit FootstepChanger(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mChangeDuration{};
    /* 0x30 */ sead::SafeString mFootstepKey;
};
KSYS_CHECK_SIZE_NX150(FootstepChanger, 0x40);

}  // namespace uking::behavior
