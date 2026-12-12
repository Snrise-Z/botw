#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class SeqTimeredAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SeqTimeredAction, ksys::act::ai::Ai)
public:
    explicit SeqTimeredAction(const InitArg& arg);
    ~SeqTimeredAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mActionTime_s{};
    // 0x40
    f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(SeqTimeredAction, 0x48);

}  // namespace uking::ai
