#pragma once

#include "Game/Actor/AI/aiMessageSenderOpenDoor.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace ksys::act {
class AwarenessSource;
}

namespace uking::ai {

class NPCScheduleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCScheduleMove, ksys::act::ai::Ai)
public:
    explicit NPCScheduleMove(const InitArg& arg);
    ~NPCScheduleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void setScheduleASKeys();
    void setAwarenessMode(bool moving, bool rain_shelter);
    void setPostureASKeyString(bool moving, bool rain_shelter);
    void changeStandingOrCrouchingForm(bool crouching);
    bool sendMessageToDoorWithinOpenDistance();
    f32 getAnchorSleepGetUpDirectionAngle();

private:
    ksys::act::AwarenessSource* findDoorWithinOpenDistance();

    MessageSenderOpenDoor mOpenDoorSender;
    ksys::Timer mDoorSearchDelay{0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(NPCScheduleMove, 0x78);

}  // namespace uking::ai
