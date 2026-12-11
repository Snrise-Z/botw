#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"

namespace uking::ai {

class CreateActor : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(CreateActor, ksys::act::ai::Ai)
public:
    explicit CreateActor(const InitArg& arg);
    ~CreateActor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual sead::SafeString* getActorName();

protected:
    void calc_() override;
    void requestCreateActorAndChangeChild(ksys::act::ai::InlineParamPack* params);

    // static_param at offset 0x38
    const int* mCreatePriorityState_s{};
    // static_param at offset 0x40
    const float* mScale_s{};
    // static_param at offset 0x48
    sead::SafeString mActorName_s{};
    // 0x58
    ksys::act::BaseProcHandle mHandle;
};

KSYS_CHECK_SIZE_NX150(CreateActor, 0x68);

}  // namespace uking::ai
