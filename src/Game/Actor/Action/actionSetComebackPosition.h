#pragma once

#include "Game/Actor/Area/Action/actionAreaActionBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class SetComebackPosition : public AreaActionBase {
    SEAD_RTTI_OVERRIDE(SetComebackPosition, AreaActionBase)
public:
    explicit SetComebackPosition(const InitArg& arg);
    ~SetComebackPosition() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool observeActor(ksys::act::ActorLinkConstDataAccess* accessor) override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x38
    const float* mAngleY_m{};
};
KSYS_CHECK_SIZE_NX150(SetComebackPosition, 0x40);

}  // namespace uking::action
