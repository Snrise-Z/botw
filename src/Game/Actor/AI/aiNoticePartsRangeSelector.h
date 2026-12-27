#pragma once

#include "Game/Actor/AI/aiNewRangeSelect.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NoticePartsRangeSelector : public NewRangeSelect {
    SEAD_RTTI_OVERRIDE(NoticePartsRangeSelector, NewRangeSelect)
public:
    explicit NoticePartsRangeSelector(const InitArg& arg);
    ~NoticePartsRangeSelector() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    f32 getDistance() override;

    // static_param at offset 0x50
    sead::SafeString mPartsName_s{};
};

}  // namespace uking::ai
