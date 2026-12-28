#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actFixedNoActionDamageCallback.h"

namespace uking::behavior {

class SetFixedNoActionDCCallBack : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetFixedNoActionDCCallBack, SetDamageCallback)
public:
    explicit SetFixedNoActionDCCallBack(const InitArg& arg);
    ~SetFixedNoActionDCCallBack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    act::FixedNoActionDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetFixedNoActionDCCallBack, 0x58);

}  // namespace uking::behavior
