#include "Game/Actor/AI/aiStoneOctarockGuardNearTarget.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

StoneOctarockGuardNearTarget::StoneOctarockGuardNearTarget(const InitArg& arg)
    : InvincibleNearTarget(arg) {}

StoneOctarockGuardNearTarget::~StoneOctarockGuardNearTarget() = default;

bool StoneOctarockGuardNearTarget::init_(sead::Heap* heap) {
    return InvincibleNearTarget::init_(heap);
}

void StoneOctarockGuardNearTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    mInvincible = false;
    InvincibleNearTarget::enter_(params);
}

bool StoneOctarockGuardNearTarget::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != 0x3000003)
        return false;

    if (isCurrentChild("ガード開始") || isCurrentChild("高速ガード開始"))
        mDamageCallback.mEnabled = false;
    return false;
}

bool StoneOctarockGuardNearTarget::shouldEndGuard(f32 distance) {
    if (!InvincibleNearTarget::shouldEndGuard(distance))
        return false;

    if (auto* awareness = mActor->getAwareness()) {
        if (auto* sensor = awareness->mSenseSensor) {
            auto& pool = sensor->getSourcePool();
            if (pool.getNumSources() > 0) {
                auto* source = pool.getSource(0);
                if (source && source->getTerrorLevel() >= static_cast<f32>(*mNoticeTerrorLevel_s))
                    return false;
            }
        }
    }
    return true;
}

void StoneOctarockGuardNearTarget::leave_() {
    InvincibleNearTarget::leave_();
}

void StoneOctarockGuardNearTarget::loadParams_() {
    InvincibleNearTarget::loadParams_();
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
}

}  // namespace uking::ai
