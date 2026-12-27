#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actIgnoreHorseDamageCallback.h"

namespace uking::behavior {

class SetIgnoreHorseDamage : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetIgnoreHorseDamage, SetDamageCallback)

public:
    explicit SetIgnoreHorseDamage(const InitArg& arg);
    ~SetIgnoreHorseDamage() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    ksys::act::DamageCallback* getDamageCallback() override;

    act::IgnoreHorseDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetIgnoreHorseDamage, 0x58);

}  // namespace uking::behavior
