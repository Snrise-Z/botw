#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SunazarashiTowing : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SunazarashiTowing, ksys::act::ai::Ai)
public:
    explicit SunazarashiTowing(const InitArg& arg);
    ~SunazarashiTowing() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isChangeable() const override;

protected:
    /// Changes to the child that follows the player while towing them.
    void changeToTowPlayerChild();
};

}  // namespace uking::ai
