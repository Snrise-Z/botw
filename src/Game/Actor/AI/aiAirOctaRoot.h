#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/aiFork2AI.h"

namespace uking {
class AirOctaDataMgr;
}

namespace uking::ai {

class AirOctaRoot : public ksys::act::ai::Fork2AI {
    SEAD_RTTI_OVERRIDE(AirOctaRoot, ksys::act::ai::Fork2AI)
public:
    explicit AirOctaRoot(const InitArg& arg);
    ~AirOctaRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // aitree_variable at offset 0x38
    void* mAirOctaDataMgr_a{};
    // The root owns the manager; the AI tree variable only stores a reference to it.
    /* 0x40 */ AirOctaDataMgr* mAirOctaDataMgr{};
};
KSYS_CHECK_SIZE_NX150(AirOctaRoot, 0x48);

}  // namespace uking::ai
