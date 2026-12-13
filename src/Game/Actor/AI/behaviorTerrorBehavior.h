#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class TerrorBehavior : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(TerrorBehavior, ksys::act::ai::Behavior)
public:
    explicit TerrorBehavior(const InitArg& arg);

    bool hasUpdateForPreDeleteCb() override;
    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;
    bool updateForPreDelete() override;

private:
    /* 0x28 */ u8 _28[0x130];
};
KSYS_CHECK_SIZE_NX150(TerrorBehavior, 0x158);

}  // namespace uking::behavior
