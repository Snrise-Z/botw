#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GreatGoddesStatueLightEffect : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GreatGoddesStatueLightEffect, ksys::act::ai::Behavior)
public:
    explicit GreatGoddesStatueLightEffect(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ sead::SafeString mFlagName;
};
KSYS_CHECK_SIZE_NX150(GreatGoddesStatueLightEffect, 0x38);

}  // namespace uking::behavior
