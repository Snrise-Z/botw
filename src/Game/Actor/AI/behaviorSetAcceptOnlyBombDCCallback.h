#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actAcceptOnlyBombDamageCallback.h"

namespace uking::behavior {

class SetAcceptOnlyBombDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetAcceptOnlyBombDCCallback, SetDamageCallback)
public:
    explicit SetAcceptOnlyBombDCCallback(const InitArg& arg);
    ~SetAcceptOnlyBombDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    const bool* mIsThroughEffectiveDamage{};
    const bool* mIsThroughDieAttribute{};
    act::AcceptOnlyBombDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetAcceptOnlyBombDCCallback, 0x68);

}  // namespace uking::behavior
