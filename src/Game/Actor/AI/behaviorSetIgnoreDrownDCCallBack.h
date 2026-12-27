#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actIgnoreDrownDamageCallback.h"

namespace uking::behavior {

class SetIgnoreDrownDCCallBack : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetIgnoreDrownDCCallBack, SetDamageCallback)

public:
    explicit SetIgnoreDrownDCCallBack(const InitArg& arg);
    ~SetIgnoreDrownDCCallBack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    ksys::act::DamageCallback* getDamageCallback() override;

    act::IgnoreDrownDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetIgnoreDrownDCCallBack, 0x58);

}  // namespace uking::behavior
