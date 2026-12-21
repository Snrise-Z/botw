#include "Game/Actor/Action/actionPlayASForDemoWithSword.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

PlayASForDemoWithSword::PlayASForDemoWithSword(const InitArg& arg) : PlayASForDemo(arg) {}

void PlayASForDemoWithSword::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayASForDemo::enter_(params);
}

void PlayASForDemoWithSword::leave_() {
    PlayASForDemo::leave_();

    auto* actor = mActor;
    if (!sead::IsDerivedFrom<uking::act::Player>(actor))
        return;

    if (*mIsHold_d) {
        actor->getWeapons()->setSlotActive(0, true);
        if (actor->getWeapons()->getProcLink(1).hasProc())
            actor->getWeapons()->setSlotActive(1, true);
    } else {
        actor->getWeapons()->setSlotActive(0, false);
        if (actor->getWeapons()->getProcLink(1).hasProc())
            actor->getWeapons()->setSlotActive(1, false);
    }
}

void PlayASForDemoWithSword::loadParams_() {
    PlayASForDemo::loadParams_();
    getDynamicParam(&mIsHold_d, "IsHold");
}

void PlayASForDemoWithSword::calc_() {
    PlayASForDemo::calc_();

    if (mActor->getASList()->invokeSequenceCallback(0x53, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true))
        setIsHold(false);
    if (mActor->getASList()->invokeSequenceCallback(0x54, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true))
        setIsHold(true);
}

}  // namespace uking::action
