#pragma once

#include <xlink2/xlink2HandleELink.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GerudoQueenWakeBoardReady : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GerudoQueenWakeBoardReady, ksys::act::ai::Action)
public:
    explicit GerudoQueenWakeBoardReady(const InitArg& arg);
    ~GerudoQueenWakeBoardReady() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /* 0x20 */ xlink2::HandleELink mSafetyZone;
};
KSYS_CHECK_SIZE_NX150(GerudoQueenWakeBoardReady, 0x30);

}  // namespace uking::action
