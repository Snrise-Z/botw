#pragma once

#include "Game/Actor/Action/actionBindAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class BindActionForManyActor : public BindAction {
    SEAD_RTTI_OVERRIDE(BindActionForManyActor, BindAction)
public:
    explicit BindActionForManyActor(const InitArg& arg);
    ~BindActionForManyActor() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void playBindAS() override;
    ksys::act::Actor* getBindParentActor() override;
    bool handleMessage_(const ksys::Message& message) override;

    // dynamic_param at offset 0xd8
    bool* mIsKeepParentActor_d{};
    // dynamic_param at offset 0xe0
    ksys::act::BaseProcLink* mParentActor_d{};
    // offset 0xe8
    ksys::act::BaseProcLink mParentActorLink;
    // offset 0xf8
    bool mIsFirstCalc{};
};
KSYS_CHECK_SIZE_NX150(BindActionForManyActor, 0x100);

}  // namespace uking::action
