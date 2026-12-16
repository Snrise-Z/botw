#include "Game/Actor/AI/aiGiantSleepReaction.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {
/// Sent when an enemy enters the area that owns this reaction's actor.
constexpr u32 cEnemyAreaEnterMessageType = 0x3000015;
/// Sent when an enemy leaves that area.
constexpr u32 cEnemyAreaLeaveMessageType = 0x3000016;
}  // namespace

GiantSleepReaction::GiantSleepReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GiantSleepReaction::~GiantSleepReaction() = default;

bool GiantSleepReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void GiantSleepReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsOutsideArea = false;
    changeChild("睡眠", nullptr);
}

void GiantSleepReaction::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (mIsOutsideArea) {
            setFinished();
        } else if (isCurrentChild("音反応")) {
            changeChild("睡眠", nullptr);
        } else {
            setFinished();
        }
    } else {
        child->isChangeable();
    }

    if (isCurrentChild("睡眠")) {
        if (!mIsOutsideArea) {
            if (auto* awareness = mActor->getAwareness()) {
                if (auto* hearing = awareness->getSensor(1)) {
                    if (hearing->getSourcePool().isBufferReady() &&
                        hearing->getSourcePool().getNumSources() >= 1 &&
                        hearing->getSourcePool().getSource(0)->getNoticeLevel() != 0) {
                        changeChild("音反応", nullptr);
                    }
                }
            }
        } else {
            setFinished();
        }
    }
}

bool GiantSleepReaction::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cEnemyAreaEnterMessageType) {
        mIsOutsideArea = false;
    } else if (message.getType().value == cEnemyAreaLeaveMessageType) {
        mIsOutsideArea = true;
    } else {
        return false;
    }
    return false;
}

void GiantSleepReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GiantSleepReaction::loadParams_() {}

}  // namespace uking::ai
