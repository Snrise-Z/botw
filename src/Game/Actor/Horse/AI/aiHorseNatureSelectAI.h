#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

/// Returns the display text that corresponds to the given horse nature (0, 1 or 2).
const char* getHorseNatureText(s32 nature);

class HorseNatureSelectAI : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(HorseNatureSelectAI, ksys::act::ai::Ai)
public:
    explicit HorseNatureSelectAI(const InitArg& arg);
    ~HorseNatureSelectAI() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
};

}  // namespace uking::ai
