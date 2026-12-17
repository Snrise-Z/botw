#include "Game/Actor/Action/actionEventPickOutFromPorch.h"

#include "Game/Actor/actPickOutFromPorch.h"
#include "Game/Actor/actWeapon.h"
#include "Game/UI/uiPauseMenuDataMgr.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::action {

EventPickOutFromPorch::EventPickOutFromPorch(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EventPickOutFromPorch::~EventPickOutFromPorch() = default;

bool EventPickOutFromPorch::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: the two trailing float arguments are read from global constants in the original
// but are materialised from the local constant pool here. The values and arguments are identical.
void EventPickOutFromPorch::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* item = ui::PauseMenuDataMgr::instance()->getLastAddedItem();
    if (!item->isInInventory()) {
        setFailed();
        return;
    }

    act::WeaponModifierInfo modifier(*item);
    sead::FixedSafeString<64> name;
    if (item->getType() == ui::PouchItemType::Arrow)
        name = item->getName();
    else
        ksys::act::getSameGroupActorName(&name, item->getName());

    if (*mIsUseCarryBox_d) {
        if (act::requestPlayerCarryBoxPutNonWeaponItem(
                name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap()))
            setFinished();
    }

    if (isFinished() || isFailed())
        return;

    act::createActorPickOutFromPorch(name.cstr(),
                                     ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
                                     item->getValue(), modifier, &mProcHandle, 0.8f, -0.8f);
}

void EventPickOutFromPorch::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventPickOutFromPorch::loadParams_() {
    getStaticParam(&mPickOutItemType_s, "PickOutItemType");
    getDynamicParam(&mIsUseCarryBox_d, "IsUseCarryBox");
}

void EventPickOutFromPorch::calc_() {
    if (isFinished() || isFailed())
        return;

    if (mProcHandle.hasProcCreationFailed()) {
        setFailed();
        mProcHandle.deleteProcIfFailed();
        return;
    }

    if (!mProcHandle.isProcReady())
        return;

    if (!act::finishCreateActorPickOutFromPorch(&mProcHandle)) {
        setFailed();
        return;
    }

    setFinished();
}

}  // namespace uking::action
