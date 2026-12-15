#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class TargetBaitTypeSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(TargetBaitTypeSelect, ksys::act::ai::Ai)
public:
    explicit TargetBaitTypeSelect(const InitArg& arg);
    ~TargetBaitTypeSelect() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void changeToBaitTypeChild(ksys::act::ai::InlineParamPack* params);

    // 0x38
    u8 _38[0x8];  // never referenced by decompiled code
    // aitree_variable at offset 0x40
    void* mTargetBaitActorLink_a{};
};
KSYS_CHECK_SIZE_NX150(TargetBaitTypeSelect, 0x48);

}  // namespace uking::ai
