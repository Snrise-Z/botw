#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Effect/eftXLinkEffect.h"

namespace uking::ai {

class KorokStartStandRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KorokStartStandRoot, ksys::act::ai::Ai)
public:
    explicit KorokStartStandRoot(const InitArg& arg);
    ~KorokStartStandRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Set once the "Start" effect has been emitted; cleared while the actor is not fully set up.
    /* 0x38 */ bool mIsStartEffectEmitted{};
    /* 0x40 */ eft::Effect mStartEffect;
};
KSYS_CHECK_SIZE_NX150(KorokStartStandRoot, 0x60);

}  // namespace uking::ai
