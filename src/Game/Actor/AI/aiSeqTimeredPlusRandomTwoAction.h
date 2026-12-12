#pragma once

#include "Game/Actor/AI/aiSeqTimeredTwoAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class SeqTimeredPlusRandomTwoAction : public SeqTimeredTwoAction {
    SEAD_RTTI_OVERRIDE(SeqTimeredPlusRandomTwoAction, SeqTimeredTwoAction)
public:
    explicit SeqTimeredPlusRandomTwoAction(const InitArg& arg);
    ~SeqTimeredPlusRandomTwoAction() override;

    s32 getFirstActionTime() const override;
    s32 getSecondActionTime() const override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x70
    const int* mFirstActionRandMax_s{};
    // static_param at offset 0x78
    const int* mSecondActionRandMax_s{};
};
KSYS_CHECK_SIZE_NX150(SeqTimeredPlusRandomTwoAction, 0x80);

}  // namespace uking::ai
