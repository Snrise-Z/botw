#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetDirLRSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetDirLRSelect, ksys::act::ai::Ai)
public:
    explicit TargetDirLRSelect(const InitArg& arg);
    ~TargetDirLRSelect() override;

    bool isFailed() const override;
    bool isFinished() const override;
    bool isChangeable() const override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

    /// Returns which side of the actor's front direction its enemy target is on: 0 for left,
    /// 1 for right, or 0xff if there is no enemy target.
    virtual u8 getTargetDirLR();

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(TargetDirLRSelect, 0x38);

}  // namespace uking::ai
