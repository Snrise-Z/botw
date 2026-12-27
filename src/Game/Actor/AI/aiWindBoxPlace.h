#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/World/worldWindBox.h"

namespace uking::ai {

class WindBoxPlace : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(WindBoxPlace, ksys::act::ai::Ai)
public:
    explicit WindBoxPlace(const InitArg& arg);
    ~WindBoxPlace() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool hasUpdateForPreDeleteCb() override;
    bool updateForPreDelete() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const float* mRadius_s{};
    // static_param at offset 0x40
    const float* mMaxSpeed_s{};
    // map_unit_param at offset 0x48
    const int* mDirection_m{};
    // map_unit_param at offset 0x50
    const float* mWindSpeed_m{};

    ksys::world::WindBox mWindBox;
};
KSYS_CHECK_SIZE_NX150(WindBoxPlace, 0x88);

}  // namespace uking::ai
