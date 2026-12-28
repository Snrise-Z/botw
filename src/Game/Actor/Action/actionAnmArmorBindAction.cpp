#include "Game/Actor/Action/actionAnmArmorBindAction.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/SystemTimers.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

AnmArmorBindAction::AnmArmorBindAction(const InitArg& arg) : ArmorBindAction(arg) {}

AnmArmorBindAction::~AnmArmorBindAction() = default;

bool AnmArmorBindAction::init_(sead::Heap* heap) {
    return ArmorBindAction::init_(heap);
}

void AnmArmorBindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ArmorBindAction::enter_(params);
}

void AnmArmorBindAction::leave_() {
    ArmorBindAction::leave_();
}

void AnmArmorBindAction::loadParams_() {
    ArmorBindAction::loadParams_();
}

bool AnmArmorBindAction::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != 0x04000001)
        return false;

    // Synchronize the armor's Loop animation to the global frame counter.
    if (auto* as = mActor->getASList()) {
        if (const auto* timers = ksys::SystemTimers::instance()) {
            constexpr u32 cycle = 300;
            const f32 frame = u32(timers->mFrameCounterB) % cycle;
            as->setSequenceValue(0, 1, (timers->mVfrTimer + frame) / cycle);
        }
    }
    return true;
}

void AnmArmorBindAction::calc_() {
    ArmorBindAction::calc_();
}

}  // namespace uking::action
