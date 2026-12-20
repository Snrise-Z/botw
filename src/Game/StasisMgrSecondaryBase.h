#pragma once

#include <math/seadMatrix.h>

#include <xlink2/xlink2HandleELink.h>

namespace ksys {
class Message;
namespace act {
class Actor;
}  // namespace act
}  // namespace ksys

namespace uking {

/// The secondary interface of StasisMgr; messages and locked effects are also exposed through it.
class StasisMgrSecondaryBase {
public:
    virtual int receiveMessage(ksys::act::Actor* actor, const ksys::Message& message) = 0;
    virtual void sendMessageToActor(ksys::act::Actor* actor, s32 message,
                                    bool on_processing_thread) = 0;
    virtual s32 emitLockedTraceEffect(const sead::Matrix34f& mtx) = 0;
    virtual s32 setLockedTraceEffectMtx(const sead::Matrix34f& mtx, s32 index) = 0;
    virtual xlink2::HandleELink* getTargetELinkForActor(ksys::act::Actor* actor) = 0;
};

}  // namespace uking
