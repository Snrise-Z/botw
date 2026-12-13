#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actModelBindInfo.h"

namespace uking::ai {

class LastBossThunderRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LastBossThunderRoot, ksys::act::ai::Ai)
public:
    explicit LastBossThunderRoot(const InitArg& arg);
    ~LastBossThunderRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    // 0x38
    bool mIsModelBound{};
    // 0x40
    ksys::act::ModelBindInfo mModelBindInfo;
    // 0xe0
    ksys::act::BaseProcLink mProcLink;
};
KSYS_CHECK_SIZE_NX150(LastBossThunderRoot, 0xf0);

}  // namespace uking::ai
