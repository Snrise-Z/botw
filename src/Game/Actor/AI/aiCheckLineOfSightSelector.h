#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class CheckLineOfSightSelector : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CheckLineOfSightSelector, ksys::act::ai::Ai)
public:
    explicit CheckLineOfSightSelector(const InitArg& arg);
    ~CheckLineOfSightSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Writes the direction the actor prefers to look in to @a out.
    virtual void getPreferredDir(sead::Vector3f& out) const;

    // static_param at offset 0x38
    const int* mDirectionNum_s{};
    // static_param at offset 0x40
    const float* mDirectionAngle_s{};
    // static_param at offset 0x48
    const float* mDistance_s{};
    // static_param at offset 0x50
    const float* mRadiusScale_s{};
};

}  // namespace uking::ai
