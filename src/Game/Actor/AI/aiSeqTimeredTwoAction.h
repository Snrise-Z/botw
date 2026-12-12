#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class SeqTimeredTwoAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SeqTimeredTwoAction, ksys::act::ai::Ai)
public:
    explicit SeqTimeredTwoAction(const InitArg& arg);
    ~SeqTimeredTwoAction() override;

    virtual s32 getFirstActionTime() const;
    virtual s32 getAllActionTime() const;
    virtual s32 getSecondActionTime() const;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mFirstActionTime_s{};
    // static_param at offset 0x40
    const int* mSecondActionTime_s{};
    // static_param at offset 0x48
    const int* mAllActionTime_s{};
    // 0x50
    ksys::Timer mFirstTimer;
    // 0x5c
    ksys::Timer mSecondTimer;
    // 0x68
    bool mHasFirstAction{true};
};
KSYS_CHECK_SIZE_NX150(SeqTimeredTwoAction, 0x70);

}  // namespace uking::ai
