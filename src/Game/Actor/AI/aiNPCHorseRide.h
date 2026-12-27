#pragma once

#include "Game/Actor/Action/actionMessageSenderHorseRideChase.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideMoveTo.h"
#include "Game/Actor/Action/actionMessageSenderHorseRideTurn.h"
#include "Game/Actor/Horse/AI/aiRideHorseNonPlayer.h"
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actEventBindUnit.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"

namespace uking::ai {

class NPCHorseRide : public RideHorseNonPlayer {
    SEAD_RTTI_OVERRIDE(NPCHorseRide, RideHorseNonPlayer)
public:
    explicit NPCHorseRide(const InitArg& arg);
    ~NPCHorseRide() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool hasPreDeleteCb() override;
    void onPreDelete() override;

protected:
    void calc_() override;
    void changeToRide() override;

    /* 0x0e0 */ const int* mGearLevel_s{};
    /* 0x0e8 */ const int* mGearResetPathNum_s{};
    /* 0x0f0 */ const float* mPlayerNearDistance_s{};
    /* 0x0f8 */ bool mReinsAttached = false;
    /* 0x0f9 */ bool mSaddleAttached = false;
    /* 0x0fa */ bool mSendInitialRoutePoint = false;
    /* 0x0fb */ bool mGearOverridden = false;
    /* 0x0fc */ bool mDetected = false;
    /* 0x0fd */ bool mMoveFinished = false;
    /* 0x0fe */ bool mMoveFailed = false;
    /* 0x100 */ s32 mGear = 0;
    /* 0x104 */ s32 mPointsSinceGearReset = 0;
    /* 0x108 */ f32 mRoutePointWaitFrames = 0.0f;
    /* 0x110 */ act::NPC* mNPC = nullptr;
    /* 0x118 */ act::NPC::RideTarget mRideTarget{sead::Vector3f::zero, sead::Vector3f::zero};
    /* 0x130 */ ksys::Timer mWaitAfterEventTimer;
    /* 0x13c */ ksys::Timer mRainGearDelay;
    /* 0x148 */ bool mHasRainShelter = false;
    /* 0x149 */ bool mRainShelterPending = false;
    /* 0x14c */ sead::Vector3f mShelterPos;
    /* 0x158 */ ksys::MesTransceiverId mShelterSender;
    /* 0x170 */ action::MessageSenderHorseRideMoveTo::Data mHorseMove;
    /* 0x1c0 */ action::MessageSenderHorseRideTurn::Data mHorseTurn;
    /* 0x210 */ action::MessageSenderHorseRideChase::Data mHorseChase;
    /// Borrowed tree slot. A missing EventBindUnit key yields a shared fallback slot.
    /* 0x268 */ void* mEventBindUnit_a{};
    /* 0x270 */ EventBindUnit mEventBindUnit;
};
KSYS_CHECK_SIZE_NX150(NPCHorseRide, 0x280);

}  // namespace uking::ai
