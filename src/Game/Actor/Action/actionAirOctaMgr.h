#pragma once

#include <container/seadRingBuffer.h>
#include <math/seadVector.h>
#include "Game/Actor/AI/aiAirOctaDataMgr.h"
#include "Game/Actor/Action/actionActorOnBoardMessage.h"
#include "Game/Actor/Action/actionMessageSenderSetParentActor.h"
#include "Game/Actor/System/actMessageReceiverEnemyNotice.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// A fixed-size ring of message payloads. Returns a pointer to the next writable payload so that
/// the caller can fill it in; when the ring is full the oldest payload is overwritten.
template <typename T, s32 N>
class MessageRing : public sead::RingBuffer<T> {
public:
    MessageRing() { sead::RingBuffer<T>::setBuffer(N, mData); }

    T* getNext() {
        if (this->mSize >= this->mCapacity) {
            this->mHead = this->mHead + 1 < this->mCapacity ? this->mHead + 1 : 0;
            --this->mSize;
        }
        T* item = this->unsafeGet(this->mSize);
        ++this->mSize;
        return item;
    }

private:
    T mData[N];
};

/// The user data of the control message (0x080000c8) that AirOctaMgr sends to the octas it
/// manages. The first word tells the receiver what to do; the pointer at 0x08 refers to the
/// shared octa data.
struct OctaMessage {
    /* 0x00 */ u32 mMessageKind{};
    /* 0x04 */ u32 _4{};
    /* 0x08 */ AirOctaDataMgr::AirOctaData* mData{};
    /* 0x10 */ u32 mParam{};
    /* 0x14 */ f32 mValue{};
    /* 0x18 */ u8 _18[0x10];
};
KSYS_CHECK_SIZE_NX150(OctaMessage, 0x28);

class AirOctaMgr : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(AirOctaMgr, ksys::act::ai::Action)
public:
    explicit AirOctaMgr(const InitArg& arg);
    ~AirOctaMgr() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    /// A link to an actor that this action manages, and whether it is excluded from tracking.
    struct OctaActorLink {
        /* 0x00 */ ksys::act::BaseProcLink mProcLink;
        /* 0x10 */ bool mIsRevivalLink{};
    };

    /// Updates the state of the board the octas are standing on and returns whether the board is
    /// still valid.
    bool updateBoardState();
    /// Sends the queued control messages to the octas.
    void sendOctaMessages();
    void updateBoardContacts();
    void updateOctaAwareness(ksys::act::AwarenessInstance* awareness);
    /// Sets the "leave" flag when an octa is far enough away from the board.
    void updateOctaLeaveDistance(ksys::act::AwarenessInstance* awareness);
    void updateHungActorHeight(ksys::act::AwarenessInstance* awareness);
    void updateOctaAutoPlacement();

    // 0x20
    const float* mLeaveDistance_s{};
    // 0x28
    const float* mLeaveDownY_s{};
    // 0x30
    const float* monGraundEscapeDist_s{};
    // 0x38
    const float* mPlayerLostTime_s{};
    // 0x40
    const float* mMoveDis_m{};
    // 0x48
    const bool* mReactHorn_m{};

    // 0x50: position the board had when the action started.
    sead::Vector3f mStartPosition{sead::Vector3f::zero};
    // 0x5c: never referenced by decompiled code.
    /* 0x5c */ u32 _5c{};
    // 0x60: number of links in mOctaActorLinks.
    s32 mOctaActorCount{};
    // 0x68
    OctaActorLink* mOctaActorLinks{};
    // 0x70: link to the board the octas are standing on.
    ksys::act::BaseProcLink mBoardLink;
    // 0x80
    uking::act::MessageReceiverEnemyNotice mEnemyNotice;

    // 0xf0: only initialised by the constructor; no decompiled function reads these yet.
    /* 0xf0 */ u32 mFlags2{};
    /* 0xf4 */ u32 _f4{};
    /* 0xf8 */ f32 mValue{1.0f};
    /* 0xfc */ bool mFlag{};
    // 0x100
    ksys::act::BaseProcLink mManagerLink;

    // 0x110: octa data shared with the octa AIs through OctaMessage.
    AirOctaDataMgr::AirOctaData mData;
    // 0x1c8: control messages that have been sent to the octas.
    MessageRing<OctaMessage, 8> mMessages;
    // 0x320: on-board notifications that have been sent to the board.
    MessageRing<ActorOnBoardMessage, 2> mOnBoardMessages;
    // 0x350
    u32 mSomething{};
    // 0x354: bit flags that control the state machine.
    u32 mFlags{2};
    // 0x358
    MessageSenderSetParentActor mSetParentActor;
};
KSYS_CHECK_SIZE_NX150(AirOctaMgr, 0x388);

}  // namespace uking::action
