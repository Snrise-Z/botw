#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GuardTgtControl : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GuardTgtControl, ksys::act::ai::Behavior)
public:
    explicit GuardTgtControl(const InitArg& arg);
    ~GuardTgtControl() override;

    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ sead::SafeString mGuardTgtName;
    /* 0x38 */ bool mGuardActive{};
};
KSYS_CHECK_SIZE_NX150(GuardTgtControl, 0x40);

}  // namespace uking::behavior
