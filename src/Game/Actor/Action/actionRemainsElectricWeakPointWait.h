#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// Damage callback that reacts to damage dealt to the electric relic weak point.
class RemainsElectricWeakPointWaitDamageCallback : public ksys::act::DamageCallback {
    SEAD_RTTI_OVERRIDE(RemainsElectricWeakPointWaitDamageCallback, ksys::act::DamageCallback)
public:
    void call(u32* a1, s32* a2, u32* a3, u32* a4, u32* a5, u64 a6) override;
};
KSYS_CHECK_SIZE_NX150(RemainsElectricWeakPointWaitDamageCallback, 0x28);

class RemainsElectricWeakPointWait : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(RemainsElectricWeakPointWait, ksys::act::ai::Action)
public:
    explicit RemainsElectricWeakPointWait(const InitArg& arg);
    ~RemainsElectricWeakPointWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // 0x20
    RemainsElectricWeakPointWaitDamageCallback mDamageCallback;
    // 0x48
    ksys::act::BaseProcLink mProcLink;
    // 0x58
    ksys::MessageTransceiverTxOnly mMessageTransceiver;
    // 0xa8: index of the weak point (FL/FR/BL/BR), or -1 if it was not recognised
    s32 mIndex = -1;
};
KSYS_CHECK_SIZE_NX150(RemainsElectricWeakPointWait, 0xb0);

/// Keeps the weak point life stored in game data in sync with the actor's life.
void syncElectricRelicWeakPointLifeWithGameData(RemainsElectricWeakPointWait* self);

}  // namespace uking::action
