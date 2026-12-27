#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::ai {

class ItemConductor : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(ItemConductor, ksys::act::ai::Ai)
public:
    explicit ItemConductor(const InitArg& arg);
    ~ItemConductor() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /* 0x38 */ eft::Effect mNoticeEffect;
    /* 0x58 */ eft::Effect mRuneEffect;
    /// Emit the selected rune's effect on the next transition to the held state.
    /* 0x78 */ bool mRuneEffectPending{};
};
KSYS_CHECK_SIZE_NX150(ItemConductor, 0x80);

}  // namespace uking::ai
