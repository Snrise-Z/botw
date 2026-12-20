#include "Game/Actor/AI/aiAddBasicLinkOn.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AddBasicLinkOn::AddBasicLinkOn(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mSender(&getActor()->getMessageTransceiver()) {}

AddBasicLinkOn::~AddBasicLinkOn() = default;

bool AddBasicLinkOn::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AddBasicLinkOn::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mOnlyOne_s) {
        ksys::act::Actor* actor = getActor();
        if (sead::IsDerivedFrom<uking::act::Enemy>(actor)) {
            // Only one enemy may react to the signal; the enemy is flagged so that it ignores any
            // further "basic signal on" requests.
            auto* enemy = static_cast<uking::act::Enemy*>(actor);
            if (!enemy->mInterestTargetFlags.isOnBit(9)) {
                enemy->mInterestTargetFlags.setBit(9);
                getActor()->emitBasicSigOn();

                if (*mIsBroadCastOnlyOne_s) {
                    // The actor is looked up before the payload is locked: the payload link is
                    // handed over to the other actors along with the broadcast message.
                    ksys::act::Actor* broadcast_actor = getActor();
                    mSender.mPayload.mLock.lock();
                    mSender.mPayload.mLink.acquire(broadcast_actor, false);
                    mSender.mPayload.mLock.unlock();
                    sendMessageToRegistedBroadCastTag(getActor(), &mSender, nullptr);
                }
            }
        }
    } else {
        // Turn the basic signal on unconditionally.
        getActor()->emitBasicSigOn();
    }

    changeChild("行動", params);
}

void AddBasicLinkOn::calc_() {}

void AddBasicLinkOn::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool AddBasicLinkOn::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool AddBasicLinkOn::isFinished() const {
    return getCurrentChild()->isFinished();
}

void AddBasicLinkOn::loadParams_() {
    getStaticParam(&mOnlyOne_s, "OnlyOne");
    getStaticParam(&mIsBroadCastOnlyOne_s, "IsBroadCastOnlyOne");
}

}  // namespace uking::ai
