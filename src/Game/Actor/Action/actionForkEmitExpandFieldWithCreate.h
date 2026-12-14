#pragma once

#include "Game/Actor/Action/actionForkEmitExpandField.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class ForkEmitExpandFieldWithCreate : public ForkEmitExpandField {
    SEAD_RTTI_OVERRIDE(ForkEmitExpandFieldWithCreate, ForkEmitExpandField)
public:
    explicit ForkEmitExpandFieldWithCreate(const InitArg& arg);
    ~ForkEmitExpandFieldWithCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    ksys::act::BaseProcLink& getEmitterActorLink() override;

    // static_param at offset 0x90
    const float* mScaleTime_s{};
    // static_param at offset 0x98
    const bool* mIsReuseActor_s{};
    // static_param at offset 0xa0
    const bool* mIsSetPartsLink_s{};
    // link to the actor this action emitted, or the dummy link if the actor was emitted as a
    // parts actor instead (see getEmitterActorLink).
    /* 0xa8 */ ksys::act::BaseProcLink mEmitterActorLink;
};

KSYS_CHECK_SIZE_NX150(ForkEmitExpandFieldWithCreate, 0xb8);

}  // namespace uking::action
