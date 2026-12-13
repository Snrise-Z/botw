#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys::phys {
class RayCastForRequest;
}

namespace uking::ai {

class LineCheckTag : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LineCheckTag, ksys::act::ai::Ai)
public:
    explicit LineCheckTag(const InitArg& arg);
    ~LineCheckTag() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    void setupLineCheckRay();

    // 0x38
    ksys::phys::RayCastForRequest* mRay{};
    // map_unit_param at offset 0x40
    const int* mLineCheckType_m{};
    // map_unit_param at offset 0x48
    const sead::Vector3f* mLineCheckVec_m{};
};
KSYS_CHECK_SIZE_NX150(LineCheckTag, 0x50);

}  // namespace uking::ai
