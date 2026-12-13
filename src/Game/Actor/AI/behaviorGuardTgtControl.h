#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GuardTgtControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GuardTgtControl, ksys::act::ai::Behavior)
public:
    explicit GuardTgtControl(const InitArg& arg);

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ u8 _28[0x18];
};
KSYS_CHECK_SIZE_NX150(GuardTgtControl, 0x40);

}  // namespace uking::behavior
