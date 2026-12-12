#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetInAreaSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetInAreaSelect, ksys::act::ai::Ai)
public:
    explicit TargetInAreaSelect(const InitArg& arg);
    ~TargetInAreaSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Returns whether the actor's target is inside the area defined by the subclass.
    virtual bool isTargetInArea() const = 0;

    /// Adds subclass-specific parameters to the pack that is passed to the next child.
    virtual void addChildParams(ksys::act::ai::InlineParamPack* params);
    /// Adds the target position parameter to the pack that is passed to the next child.
    virtual void addTargetPosToChildParams(ksys::act::ai::InlineParamPack* params);

    // static_param at offset 0x38
    const int* mOption_s{};
};

}  // namespace uking::ai
