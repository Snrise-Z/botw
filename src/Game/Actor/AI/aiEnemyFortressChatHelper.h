#pragma once

#include "Game/Actor/AI/aiMessageReceiverCautionAtPos.h"
#include "Game/Actor/AI/aiMessageReceiverFortressChatCall.h"
#include "Game/Actor/AI/aiMessageReceiverFortressChatEnd.h"
#include "Game/Actor/AI/aiMessageReceiverFortressChatSpeak.h"
#include "Game/Actor/AI/aiMessageReceiverFortressChatTurn.h"
#include "Game/Actor/AI/aiMessageReceiverFortressChatViewTarget.h"
#include "Game/Actor/AI/aiMessageReceiverFortressDance.h"
#include "Game/Actor/AI/aiMessageSenderBroadCastUnregister.h"
#include "Game/Actor/AI/aiMessageSenderFortressChatBreakOff.h"
#include "Game/Actor/AI/aiMessageSenderFortressChatReply.h"
#include "Game/Actor/AI/aiMessageSenderFortressChatViewTargetRequest.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Drives the fortress chat state machine of the enemy that owns it: it reacts to the chat
/// messages sent by the other fortress enemies and changes the owner's AI child accordingly.
///
/// The members are exposed because the owner's AI directly manipulates the shared state flags.
class EnemyFortressChatHelper {
public:
    EnemyFortressChatHelper(const ksys::act::ai::ActionBase::InitArg& arg,
                            ksys::act::ai::Ai* owner);
    virtual ~EnemyFortressChatHelper();

    bool init(sead::Heap* heap);
    void enter();
    void calc();
    void leave();
    void loadParams();

    /// Forwards a message to the chat message handlers.
    bool handleMessage(const ksys::Message& message);

    /// Advances the state machine for the current child. Returns 1 when the owner should call out,
    /// 2 when it should listen, 3 when it is eating and 0 otherwise.
    int updateChildState();

    /// Processes the chat messages that were received. Returns 3 when the owner is eating, 2 when
    /// it should react to a received message, and another value otherwise.
    int handleReceivedMessagesMaybe();
    /// Bits of mFlags.
    enum Flag : u8 {
        /// The owner is not allowed to change its child.
        Blocked = 0x01,
        /// An eat request has been applied.
        EatActive = 0x08,
        /// The current child is the eat action.
        Eating = 0x20,
    };

    // aitree_variable at offset 0x08
    /* 0x08 */ bool* mIsNextActionReserved_a{};
    /* 0x10 */ ksys::act::ai::Ai* mOwner{};
    // static_param at offset 0x18
    /* 0x18 */ const int* mReactDelayMin{};
    // static_param at offset 0x20
    /* 0x20 */ const int* mReactDelayMax{};
    // static_param at offset 0x28
    /* 0x28 */ const int* mDanceReactRand{};
    // static_param at offset 0x30
    /* 0x30 */ const int* mTalkEndDelayMin{};
    // static_param at offset 0x38
    /* 0x38 */ const int* mTalkEndDelayMax{};
    // static_param at offset 0x40
    /* 0x40 */ const int* mTalkChangeViewTargetTimerMin{};
    // static_param at offset 0x48
    /* 0x48 */ const int* mTalkChangeViewTargetTimerMax{};
    // static_param at offset 0x50
    /* 0x50 */ sead::SafeString mFortressTag{};

    /* 0x60 */ MessageReceiverFortressChatCall mChatCall;
    /* 0xb0 */ MessageReceiverFortressChatTurn mChatTurn;
    /* 0x100 */ MessageReceiverFortressChatSpeak mChatSpeak;
    /* 0x150 */ MessageSenderFortressChatBreakOff mBreakOff;
    /* 0x180 */ MessageReceiverFortressChatEnd mChatEnd;
    /* 0x1d0 */ MessageSenderFortressChatReply mReply;
    /* 0x200 */ MessageReceiverFortressDance mDance;
    /* 0x250 */ uking::act::MessageSenderBroadCast mBroadCast;
    /* 0x280 */ MessageSenderBroadCastUnregister mUnregister;
    /* 0x2b0 */ MessageReceiverFortressChatViewTarget mViewTarget;
    /* 0x300 */ MessageSenderFortressChatViewTargetRequest mViewTargetRequest;
    /* 0x330 */ MessageReceiverCautionAtPos mCautionAtPos;

    /* 0x370 */ u32 _370{};
    /* 0x378 */ ksys::MesTransceiverId mPartnerId;
    /* 0x390 */ ksys::act::BaseProcLink mPartnerLink;
    /* 0x3a0 */ ksys::act::BaseProcLink mTargetActorLink;
    /* 0x3b0 */ f32 mTalkTimer{};
    /* 0x3b4 */ f32 mReactionTimer{};
    /* 0x3b8 */ u8 _3b8[0x10];
    /* 0x3c8 */ u8 mFlags{};
};
KSYS_CHECK_SIZE_NX150(EnemyFortressChatHelper, 0x3D0);

}  // namespace uking::ai
