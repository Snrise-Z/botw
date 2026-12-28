#pragma once

#include "Game/Actor/AI/behaviorSetDamageCallback.h"
#include "Game/Actor/Damage/actPopPoolDamageAttrDamageCallback.h"

namespace uking::behavior {

class SetPopPoolDamageAttrDCCallback : public SetDamageCallback {
    SEAD_RTTI_OVERRIDE(SetPopPoolDamageAttrDCCallback, SetDamageCallback)
public:
    explicit SetPopPoolDamageAttrDCCallback(const InitArg& arg);
    ~SetPopPoolDamageAttrDCCallback() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

protected:
    ksys::act::DamageCallback* getDamageCallback() override;

private:
    const s32* mAttrForSmall{};
    const s32* mAttrForFinish{};
    act::PopPoolDamageAttrDamageCallback mDamageCallback;
};
KSYS_CHECK_SIZE_NX150(SetPopPoolDamageAttrDCCallback, 0x70);

}  // namespace uking::behavior
