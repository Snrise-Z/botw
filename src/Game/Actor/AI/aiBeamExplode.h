#pragma once

#include "Game/Actor/AI/aiSimpleBeamExplode.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class BeamExplode : public SimpleBeamExplode {
    SEAD_RTTI_OVERRIDE(BeamExplode, SimpleBeamExplode)
public:
    explicit BeamExplode(const InitArg& arg);
    ~BeamExplode() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void onPreImpactEnd() override;
    /// Changes to the child that runs the explosion effect.
    virtual void changeToExplode();
};
KSYS_CHECK_SIZE_NX150(BeamExplode, 0x58);

}  // namespace uking::ai
