#pragma once

#include <math/seadMatrix.h>
#include <prim/seadTypedBitFlag.h>

#include "Game/Actor/AI/aiBigCannon.h"
#include "Game/Actor/AI/aiMessageSender8000000.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "gsys/gsysModelAccessKey.h"

namespace uking::ai {

class YunBoCannon : public BigCannon {
    SEAD_RTTI_OVERRIDE(YunBoCannon, BigCannon)
public:
    explicit YunBoCannon(const InitArg& arg);
    ~YunBoCannon() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    void leave_() override;
    void loadParams_() override;

    void setLaunchedBallTargetPos(ksys::act::Actor* target, ksys::act::Actor* ball) override;
    void setLaunchedBallCannonSpot(ksys::act::Actor* ball) override;

protected:
    /// State bits of the loading/firing sequence, driven by the messages sent by the cannon ball.
    enum class Flag : u16 {
        /// Set when the ball acknowledges a load request (message 0x80005e).
        BallReady = 0x01,
        /// Set when the loading hatch has been opened (message 0x80005f).
        HatchOpened = 0x02,
        /// Set by message 0x800061.
        FireRequested = 0x04,
        /// Set after the target transform was sent to the loaded ball.
        MatrixSent = 0x10,
        /// Set by message 0x800060; makes the cannon send Yunbo away.
        LeaveYunbo = 0x20,
        /// Set while the player is on the cannon, requesting the ball to load.
        LoadRequested = 0x40,
        /// BallReady and LoadRequested; together they start the loading sequence.
        ReadyToLoad = 0x41,
    };

    bool acquireBroadcastLink();
    void sendMessageToLinkedActor(const sead::Matrix34f& mtx, ksys::MessageType type,
                                  bool on_processing_thread);

    // static_param at offset 0x130
    sead::SafeString mReturnAnchorName_s{};
    // map_unit_param at offset 0x140
    const int* mCannonSpot_m{};
    // map_unit_param at offset 0x148
    sead::SafeString mActorName_m{};
    /* 0x158 */ gsys::BoneAccessKeyEx mHoleBoneHandle;
    /* 0x190 */ MessageSender8000000 mSender;
    /* 0x1b8 */ sead::Matrix34f mMatrix = sead::Matrix34f::ident;
    /* 0x1e8 */ ksys::MessageType mMessageType{0x08000000};
    /* 0x1ec */ uking::act::SpinLock mLock;
    /* 0x1f0 */ uking::act::MessageSenderBroadCast mBroadCast;
    /* 0x220 */ ksys::act::BaseProcLink mLink;
    /* 0x230 */ sead::TypedBitFlag<Flag, u16> mFlags;
    /// Reset on enter; not read by the decompiled code.
    /* 0x232 */ bool mIsLinked{};
};
KSYS_CHECK_SIZE_NX150(YunBoCannon, 0x238);

}  // namespace uking::ai
