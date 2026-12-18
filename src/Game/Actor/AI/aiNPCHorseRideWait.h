#pragma once

#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class NPCHorseRideWait : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCHorseRideWait, ksys::act::ai::Ai)
public:
    explicit NPCHorseRideWait(const InitArg& arg);
    ~NPCHorseRideWait() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void loadParams_() override;

protected:
    /// Payload shared with the horse's message handler; the vector is only valid while the
    /// critical section is held.
    struct TargetPosMessage {
        sead::CriticalSection mCriticalSection;  // 0x00
        sead::Vector3f mTarget;                  // 0x40
    };
    KSYS_CHECK_SIZE_NX150(TargetPosMessage, 0x50);

    void changeToArrived();
    void changeToMove();
    /// Returns the position of the first awareness source whose terror level is at least
    /// @a terror, if there is one.
    bool findDetectedActorPos(s32 terror, sead::Vector3f* out);

    /// Target the NPC should move to; sent to the horse's move handler.
    TargetPosMessage mTargetPosMessage;  // 0x38
    /// Direction the NPC should face; sent to the horse's turn handler.
    TargetPosMessage mTargetDirectionMessage;  // 0x88
    /// Set when the horse reported that it reached the target position.
    bool mArrived = false;  // 0xd8
    /// Set while a noticed actor (or the horse) has been detected.
    bool mDetected = false;  // 0xd9
    /// Gear the NPC asks the horse to use while riding to the target.
    s32 mGear = 1;  // 0xdc
};
KSYS_CHECK_SIZE_NX150(NPCHorseRideWait, 0xe0);

}  // namespace uking::ai
