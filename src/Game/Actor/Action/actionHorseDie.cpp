#include "Game/Actor/Action/actionHorseDie.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actDieInfo.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

HorseDie::HorseDie(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseDie::~HorseDie() = default;

bool HorseDie::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseDie::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void HorseDie::leave_() {
    ksys::act::ai::Action::leave_();
}

void HorseDie::loadParams_() {
    getStaticParam(&mDyingFrames_s, "DyingFrames");
    getStaticParam(&mCheckIfStable_s, "CheckIfStable");
    getStaticParam(&mASName_s, "ASName");
}

void HorseDie::calc_() {
    ksys::act::ai::Action::calc_();
}

// NON_MATCHING: the fade-out and immediate deletion blocks are reversed; this build reloads
// the actor in each block instead of sharing the load after the death flag check.
bool HorseDie::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == 0x0380001c) {
        const auto* info = mActor->getDieInfo();
        if (info && !info->mIsDeathStarted)
            mActor->deleteAndEmit(ksys::act::BaseProc::DeleteReason::Normal);
        else
            mActor->deleteEx(ksys::act::Actor::DeleteType::FadeOut,
                             ksys::act::BaseProc::DeleteReason::Normal);
        return true;
    }
    return false;
}

}  // namespace uking::action
