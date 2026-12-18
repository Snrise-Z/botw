#include "Game/Actor/AI/aiHorseRideChaseBattleMoveBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

// Message type sent by HorseRiddenByEnemyAI when the horse ride chase failed.
constexpr u32 cChaseFailedMessage = 0x03800021;

}  // namespace

HorseRideChaseBattleMoveBase::HorseRideChaseBattleMoveBase(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

HorseRideChaseBattleMoveBase::~HorseRideChaseBattleMoveBase() = default;

bool HorseRideChaseBattleMoveBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: clang devirtualises the resetPayload call to a direct call instead of
// dispatching through the receiver's vtable.
void HorseRideChaseBattleMoveBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFailReceiver.reset();
    mFailReceiver.resetPayload();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetCenterPos(mActor), "TargetPos", -1);
    changeChild("追跡指令", &pack);
}

void HorseRideChaseBattleMoveBase::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseRideChaseBattleMoveBase::loadParams_() {
    getStaticParam(&mSlowDownDist_s, "SlowDownDist");
    getStaticParam(&mSpeedUpDist_s, "SpeedUpDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
}

// NON_MATCHING: codegen only. The gear levels and the distance zone are kept in registers in
// this build where the original keeps the gear levels in stack slots, and the distance zones are
// tested in a different order. The values, the comparisons and the changeGear calls are the same.
void HorseRideChaseBattleMoveBase::calc_() {
    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();

    // Give up on the chase once the target is too far away.
    if (child->isChangeable()) {
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        const f32 dist = (pos - *getEnemyTargetPos(mActor)).length();
        if (dist > *mBaseDist_s + *mOutDist_s) {
            setFailed();
            return;
        }
    }

    child->setDynamicParam(*getEnemyTargetCenterPos(mActor), "TargetPos");

    if (!isInDefaultAction())
        return;

    const s32 zone = getTargetDistanceZone();

    // The gear the horse the actor is riding is in, or 0 if the actor is not riding one.
    s32 gear = 0;
    if (auto* rideable = uking::act::getRideInfoActorHorseOptionsMaybe(mActor)) {
        const auto& controller = rideable->mASController;
        gear = controller.mRequestedGear != 0 ? controller.mRequestedGear : controller.mCurrentGear;
    }

    // The gear the horse the target is riding is in, or 0 if it is not riding one.
    s32 target_gear = 0;
    if (auto* link = getEnemyTargetLink(mActor)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        target_gear = accessor.getGear();
    }

    // Speed up when the target is far away, slow down when it is close.
    if (zone == 0) {
        const s32 new_gear = sead::Mathi::min(target_gear + 1, 4);
        if (gear < new_gear)
            changeGear(new_gear);
    } else if (zone == 1) {
        if (gear != target_gear)
            changeGear(target_gear);
    } else if (zone == 2) {
        const s32 new_gear = sead::Mathi::max(2, target_gear - 1);
        if (gear < target_gear || gear == new_gear)
            return;
        changeGear(new_gear);
    }
}

// NON_MATCHING: codegen only. The normalised components of the front axis stay in floating point
// registers in this build where the original moves them to general purpose registers, which also
// changes the spill slot and the frame layout. The values and the comparisons are the same.
s32 HorseRideChaseBattleMoveBase::getTargetDistanceZone() {
    auto* link = getEnemyTargetLink(mActor);
    if (!link)
        return 3;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);

    const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();

    // Project the vector to the target on the actor's front axis.
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    sead::Vector3f front = mActor->getMtx().getBase(2);
    front.normalize();
    const f32 dist = (target_pos - pos).dot(front);

    if (static_cast<s32>(*mSpeedUpDist_s) < dist)
        return 0;
    if (static_cast<s32>(*mSlowDownDist_s) > dist)
        return 2;
    return 1;
}

bool HorseRideChaseBattleMoveBase::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != cChaseFailedMessage)
        return false;

    mFailReceiver.mReceived = true;
    mFailReceiver.mSource = message.getSource();
    setFailed();
    return true;
}

}  // namespace uking::ai
