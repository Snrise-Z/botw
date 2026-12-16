#include "Game/Actor/AI/aiGyroActivateTerminal.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GyroActivateTerminal::GyroActivateTerminal(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GyroActivateTerminal::~GyroActivateTerminal() = default;

GyroActivateTerminal::AttentionBinder::~AttentionBinder() = default;

bool GyroActivateTerminal::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GyroActivateTerminal::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();

    mAttentionBinder.mReceived = false;
    mAttentionBinder.mLink.reset();
    // The original routes this call through the vtable, so call it through a pointer.
    (&mAttentionBinder)->resetPayload();
    ksys::act::enableAttClient(actor, "BootPStop");

    // The original clears this flag both before and after changing the child.
    mIsPlayerOperating = false;
    changeChild("待機");
    mIsPlayerOperating = false;
}

// NON_MATCHING: pure codegen difference. In the "待機" branch the original keeps the address of
// the binder in a register across the mLink reset and reuses it for the virtual resetPayload()
// call, while this build recomputes the address with a pre-index load; the same vtable slot is
// called on the same object.
void GyroActivateTerminal::calc_() {
    // The original looks up the current child first even though only isCurrentChild() is used.
    (void)getCurrentChild();

    if (isCurrentChild("待機")) {
        if (!mAttentionBinder.mReceived)
            return;

        auto* actor = getActor();

        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        (&mAttentionBinder)->resetPayload();
        ksys::act::disableAttClient(actor, "BootPStop");

        mIsPlayerOperating = false;
        changeChild("起動");
        return;
    }

    if (!isCurrentChild("起動"))
        return;

    const bool was_operating = mIsPlayerOperating;

    bool is_player_operating;
    {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        is_player_operating = uking::act::PlayerBase::isPlayerControlActiveMaybe(accessor);
    }

    if (was_operating) {
        if (is_player_operating)
            return;

        auto* actor = getActor();

        mAttentionBinder.mReceived = false;
        mAttentionBinder.mLink.reset();
        (&mAttentionBinder)->resetPayload();
        ksys::act::enableAttClient(actor, "BootPStop");

        mIsPlayerOperating = false;
        changeChild("待機");
    } else if (is_player_operating) {
        mIsPlayerOperating = true;
    }
}

// NON_MATCHING: pure codegen difference. The two return paths are laid out in the opposite order
// (the original branches to the false path and falls through to the true path); the same bit of
// AttentionBinder::receive()'s result is tested and the same value is returned either way.
bool GyroActivateTerminal::handleMessage_(const ksys::Message& message) {
    if (isCurrentChild("待機") && (mAttentionBinder.receive(message) & 1))
        return true;
    return false;
}

void GyroActivateTerminal::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GyroActivateTerminal::loadParams_() {}

}  // namespace uking::ai
