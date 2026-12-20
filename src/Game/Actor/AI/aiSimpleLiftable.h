#pragma once

#include "Game/Actor/AI/aiMessageReceiverGrab.h"
#include "Game/Actor/AI/aiMessageReceiverLifted.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class SimpleLiftable : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SimpleLiftable, ksys::act::ai::Ai)
public:
    explicit SimpleLiftable(const InitArg& arg);
    // NON_MATCHING: the original inlines MessageReceiverLifted::~MessageReceiverLifted() into
    // this destructor; that destructor is defined out of line, so this one calls it instead.
    // Codegen only.
    ~SimpleLiftable() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

    /// Clears the "lifted" state and its payload.
    virtual void resetLiftState();
    /// Puts the actor into the AI child state that matches how it is currently being carried.
    virtual void changeToInitialChild();
    /// Puts the actor into the "通常" (normal) child state, i.e. not being carried.
    void changeToNormalChild();
    /// Whether the actor is in the "通常" (normal) child state, i.e. not being carried.
    virtual bool isNormalState() const;
    /// Called when the actor is grabbed.
    virtual void onGrabbed();

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    // 0x38
    uking::ai::MessageReceiverGrab mGrabReceiver;
    // 0x78
    uking::ai::MessageReceiverLifted mLiftedReceiver;
    // 0xc0: the constructor zeroes these four bytes and no other code in the binary reads or
    // writes them.
    u32 _c0{};
    // 0xc4: padding; no code in the binary touches these four bytes.
    u8 _c4[4];
};
KSYS_CHECK_SIZE_NX150(SimpleLiftable, 0xc8);

}  // namespace uking::ai
