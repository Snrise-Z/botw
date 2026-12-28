#pragma once

#include "Game/Actor/AI/aiRegistedActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RegistedActorNumTwoSelect : public RegistedActor {
    SEAD_RTTI_OVERRIDE(RegistedActorNumTwoSelect, RegistedActor)
public:
    explicit RegistedActorNumTwoSelect(const InitArg& arg);
    ~RegistedActorNumTwoSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void changeToActionByNum(s32 num, ksys::act::ai::InlineParamPack* params) override;

    // static_param at offset 0x40
    const int* mNum_s{};
};
KSYS_CHECK_SIZE_NX150(RegistedActorNumTwoSelect, 0x48);

}  // namespace uking::ai
