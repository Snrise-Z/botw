#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"

namespace uking::ai {

class RemainElectricCannonBeamAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainElectricCannonBeamAttack, ksys::act::ai::Ai)
public:
    explicit RemainElectricCannonBeamAttack(const InitArg& arg);
    ~RemainElectricCannonBeamAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Acquires proc links for the nearest "Npc_oasis033" and "Animal_SunazarashiSP_B" actors.
    void acquireNearestNamedActorLinks();
    void changeToOmenChild();
    void changeToFireChild();

    // 0x38
    ksys::act::BaseProcLink mNpcLink;
    // 0x48
    ksys::act::BaseProcLink mSandSealLink;
    // 0x58
    ksys::MessageTransceiverTxOnly mMessageTransceiver;
};
KSYS_CHECK_SIZE_NX150(RemainElectricCannonBeamAttack, 0xA8);

}  // namespace uking::ai
