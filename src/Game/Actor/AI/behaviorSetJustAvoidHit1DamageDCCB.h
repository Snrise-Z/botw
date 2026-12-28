#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"

namespace uking::behavior {

class SetJustAvoidHit1DamageDCCB : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetJustAvoidHit1DamageDCCB, SetDamageCallback)
public:
    explicit SetJustAvoidHit1DamageDCCB(const InitArg& arg);
    ~SetJustAvoidHit1DamageDCCB() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    class DamageCallback : public ksys::act::DamageCallback {
        SEAD_RTTI_OVERRIDE(DamageCallback, ksys::act::DamageCallback)
    public:
        void call(u32* damage, s32* impulse, u32* min_damage, u32* reaction_type, u32* damage_type,
                  u64 damage_info) override;
    };

    DamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetJustAvoidHit1DamageDCCB, 0x58);

}  // namespace uking::behavior
