#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/AI/aiHorseLoopTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
namespace map {
class Rail;
}  // namespace map
}  // namespace ksys

namespace uking::ai {

class HorseLoopTargetAndWaitAI : public HorseLoopTarget {
    SEAD_RTTI_OVERRIDE(HorseLoopTargetAndWaitAI, HorseLoopTarget)
public:
    explicit HorseLoopTargetAndWaitAI(const InitArg& arg);
    ~HorseLoopTargetAndWaitAI() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    /// Returns the rail the horse walks along, if it is a horse.
    ksys::map::Rail* getRail() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Advances to the next rail point and tells the horse to move there. When @a reset is set,
    /// the horse's gear and the result of its last nav mesh search are reset first.
    void changeToMoveToNextRailPoint(bool reset);

    /// Picks a new wait time between mMinWaitTime_s and mMaxWaitTime_s.
    void updateWaitTime();

    // static_param at offset 0x170
    const float* mChangeWaitRate_s{};
    // static_param at offset 0x178
    const float* mMaxWaitTime_s{};
    // static_param at offset 0x180
    const float* mMinWaitTime_s{};
    // 0x188: how long the horse still has to wait at the current rail point.
    f32 mWaitTime{};
    // 0x18c: bit 0 is set while this AI holds the horse loop target slot.
    sead::BitFlag8 mSlotFlags{};
};
KSYS_CHECK_SIZE_NX150(HorseLoopTargetAndWaitAI, 0x190);

}  // namespace uking::ai
