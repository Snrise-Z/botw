#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class GiantEscapeFromDamageWater : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(GiantEscapeFromDamageWater, ksys::act::ai::Ai)
public:
    explicit GiantEscapeFromDamageWater(const InitArg& arg);
    ~GiantEscapeFromDamageWater() override;

    bool isChangeable() const override;
    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

private:
    void searchEscapePoints();
    bool getEscapePoint(sead::Vector3f* point) const;
    void changeToMove(const sead::Vector3f& point);
    void setNavGoalToTargetPos();

    ksys::Timer mRetryTimer;
};
KSYS_CHECK_SIZE_NX150(GiantEscapeFromDamageWater, 0x48);

}  // namespace uking::ai
