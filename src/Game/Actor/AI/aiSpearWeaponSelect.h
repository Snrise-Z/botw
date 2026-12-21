#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SpearWeaponSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SpearWeaponSelect, ksys::act::ai::Ai)
public:
    explicit SpearWeaponSelect(const InitArg& arg);
    ~SpearWeaponSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;
};
KSYS_CHECK_SIZE_NX150(SpearWeaponSelect, 0x38);

}  // namespace uking::ai
