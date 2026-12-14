#pragma once

#include "Game/Actor/Action/actionAreaLocationInfo.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class AreaLocation : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AreaLocation, ksys::act::ai::Action)
public:
    explicit AreaLocation(const InitArg& arg);
    ~AreaLocation() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // map_unit_param at offset 0x20
    const int* mLocationPriority_m{};
    // map_unit_param at offset 0x28
    sead::SafeString mMessageID_m{};
    // 0x38
    bool mIsInArea = false;
    // 0x40
    AreaLocationInfo mInfo;
};
KSYS_CHECK_SIZE_NX150(AreaLocation, 0x198);

}  // namespace uking::action
