#include "Game/Actor/Action/actionDemoNoAnimDrivenTurn.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

DemoNoAnimDrivenTurn::DemoNoAnimDrivenTurn(const InitArg& arg) : ForkTurn(arg) {}

// NON_MATCHING: the compiler treats this empty destructor as trivial and omits the store that
// resets the vtable pointer before the base destructor runs; the original keeps it. The base
// destructor is still called, so the behaviour is the same.
DemoNoAnimDrivenTurn::~DemoNoAnimDrivenTurn() = default;

bool DemoNoAnimDrivenTurn::init_(sead::Heap* heap) {
    return ForkTurn::init_(heap);
}

void DemoNoAnimDrivenTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkTurn::enter_(params);
}

void DemoNoAnimDrivenTurn::leave_() {
    ForkTurn::leave_();
}

void DemoNoAnimDrivenTurn::loadParams_() {
    ForkTurn::loadParams_();
    getDynamicParam(&mObjectId_d, "ObjectId");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

void DemoNoAnimDrivenTurn::calc_() {
    ForkTurn::calc_();
}

// NON_MATCHING: the compiler duplicates the small "copy the translation out of the accessor
// matrix" tail instead of sharing it between the two cases, so the function is a little larger.
// The control flow and every call are the same as the original.
// The target is selected by the "ObjectId" dynamic parameter: 1 selects the player, 4 selects the
// actor linked through the "ActorName"/"UniqueName" link data, and any other value finishes the
// action.
void DemoNoAnimDrivenTurn::getTargetPos(sead::Vector3f* out) {
    const s32 object_id = *mObjectId_d;

    if (object_id == 1) {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        *out = accessor.getActorMtx().getTranslation();
    } else if (object_id == 4) {
        ksys::act::ActorLinkConstDataAccess accessor;
        auto* obj =
            ksys::act::findLinkReferenceObj(getActor(), mActorName_d, mUniqueName_d, nullptr);
        if (!obj)
            return;

        obj->getActorWithAccessor(accessor);
        if (accessor.hasProc())
            *out = accessor.getActorMtx().getTranslation();
        else
            *out = obj->getTranslate();
    } else {
        setFinished();
    }
}

}  // namespace uking::action
