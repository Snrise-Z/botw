#pragma once

#include <container/seadBuffer.h>
#include "Game/Actor/actActorLinkEx.h"
#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class LimitedTimeredActorCreator : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LimitedTimeredActorCreator, ksys::act::ai::Ai)
public:
    explicit LimitedTimeredActorCreator(const InitArg& arg);
    ~LimitedTimeredActorCreator() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void createOneActor();
    void changeToCreate();
    KSYS_ALWAYS_INLINE void resetCreateTimer();

    // static_param at offset 0x38
    const float* mCreateTimer_s{};
    // static_param at offset 0x40
    const float* mCreateTimerRand_s{};
    // static_param at offset 0x48
    sead::SafeString mCreateActorName_s{};
    // map_unit_param at offset 0x58
    const int* mCreateLimit_m{};
    // map_unit_param at offset 0x60
    sead::SafeString mActorName_m{};
    // aitree_variable at offset 0x70
    ActorLink** mGeneratedActorLink_a{};
    // 0x78
    ActorTimer mTimer;
    // 0x90
    ksys::act::BaseProcHandle mProcHandle;
    // 0xa0
    sead::Buffer<ActorLinkEx> mLinks;
};
KSYS_CHECK_SIZE_NX150(LimitedTimeredActorCreator, 0xb0);

}  // namespace uking::ai
