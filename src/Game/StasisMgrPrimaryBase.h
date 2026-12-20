#pragma once

#include <math/seadMatrix.h>

#include <xlink2/xlink2HandleELink.h>

#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"

namespace ksys {
class Message;
namespace act {
class Actor;
}  // namespace act
}  // namespace ksys

namespace uking {

/// The primary interface of StasisMgr: receives the messages that the stasis rune sends to the
/// actors it affects and drives the locked effects.
class StasisMgrPrimaryBase : public ksys::ActorMessageTransceiver::IHandler {
public:
    StasisMgrPrimaryBase() = default;
    virtual ~StasisMgrPrimaryBase() = default;

    virtual int receiveMessage(ksys::act::Actor* actor, const ksys::Message& message) = 0;
    virtual s32 emitLockedTraceEffect(const sead::Matrix34f& mtx) = 0;
    virtual s32 setLockedTraceEffectMtx(const sead::Matrix34f& mtx, s32 index) = 0;
    virtual xlink2::HandleELink* getTargetELinkForActor(ksys::act::Actor* actor) = 0;
    /// Unused virtual hook; no decompiled code calls it yet.
    virtual void onStasisTargetChanged() {}
    virtual void sendMessageToActor(ksys::act::Actor* actor, s32 message,
                                    bool on_processing_thread) = 0;
};

}  // namespace uking
