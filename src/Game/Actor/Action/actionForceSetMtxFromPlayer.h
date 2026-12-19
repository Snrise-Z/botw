#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForceSetMtxFromPlayer : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ForceSetMtxFromPlayer, ksys::act::ai::Action)
public:
    explicit ForceSetMtxFromPlayer(const InitArg& arg);
    ~ForceSetMtxFromPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

KSYS_CHECK_SIZE_NX150(ForceSetMtxFromPlayer, 0x20);

}  // namespace uking::action
