#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actIgnoreSmallHitDamageCallback.h"

namespace uking::behavior {

class SetIgnoreSmallHitDCCallBack : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetIgnoreSmallHitDCCallBack, SetDamageCallback)
public:
    explicit SetIgnoreSmallHitDCCallBack(const InitArg& arg);
    ~SetIgnoreSmallHitDCCallBack() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    act::IgnoreSmallHitDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetIgnoreSmallHitDCCallBack, 0x58);

}  // namespace uking::behavior
