#pragma once

#include "Game/Actor/AI/aiAirOctaDataMgr.h"
#include "Game/Actor/AI/aiSeqTwoAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AirOctaBoardBurn : public SeqTwoAction {
    SEAD_RTTI_OVERRIDE(AirOctaBoardBurn, SeqTwoAction)
public:
    explicit AirOctaBoardBurn(const InitArg& arg);
    ~AirOctaBoardBurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    /// Returns the "AirOctaDataMgr" AI tree variable of the actor.
    AirOctaDataMgr* getDataMgr() const {
        return sead::DynamicCast<AirOctaDataMgr>(
            *static_cast<uking::AITreeVariableBase**>(mAirOctaDataMgr_a));
    }

    // aitree_variable at offset 0x50
    void* mAirOctaDataMgr_a{};
};
KSYS_CHECK_SIZE_NX150(AirOctaBoardBurn, 0x58);

}  // namespace uking::ai
