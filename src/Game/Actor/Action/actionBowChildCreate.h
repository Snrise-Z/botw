#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::action {

class BowChildCreate : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BowChildCreate, ksys::act::ai::Action)
public:
    explicit BowChildCreate(const InitArg& arg);
    ~BowChildCreate() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    /// Binds this actor to the model of the actor referenced by the parent actor link, at the
    /// bone named after the ID param.
    void bindCreatedChildToModel();

    // dynamic_param at offset 0x20
    int* mID_d{};
    // dynamic_param at offset 0x28
    ksys::act::BaseProcLink* mParentActor_d{};
    // offset 0x30
    ksys::act::ModelBindInfo mModelBindInfo;
};
KSYS_CHECK_SIZE_NX150(BowChildCreate, 0xd0);

}  // namespace uking::action
