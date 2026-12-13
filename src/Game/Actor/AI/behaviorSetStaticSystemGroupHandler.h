#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class SetStaticSystemGroupHandler : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(SetStaticSystemGroupHandler, ksys::act::ai::Behavior)
public:
    explicit SetStaticSystemGroupHandler(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x10];
};
KSYS_CHECK_SIZE_NX150(SetStaticSystemGroupHandler, 0x38);

}  // namespace uking::behavior
