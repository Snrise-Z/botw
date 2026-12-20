#include "Game/Actor/Action/actionSiteBossCreateIceSplinter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actSiteBoss.h"
#include "Game/Actor/actSiteBossChildActors.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

SiteBossCreateIceSplinter::SiteBossCreateIceSplinter(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

SiteBossCreateIceSplinter::~SiteBossCreateIceSplinter() = default;

bool SiteBossCreateIceSplinter::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossCreateIceSplinter::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
    playAS(mASName_s.cstr(), true, 0, 0, -1.0f);
    mIsTriggered = false;
    mCreatedMask = 0;
}

void SiteBossCreateIceSplinter::leave_() {
    ksys::act::ai::Action::leave_();
}

void SiteBossCreateIceSplinter::loadParams_() {
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mIgnitionNum_d, "IgnitionNum");
}

bool SiteBossCreateIceSplinter::tryCreateChildDevice(uking::SiteBossChildActors& children,
                                                     s32 index) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&children.mChildDeviceLinks[index], &accessor);
    if (accessor.isStateCalc())
        return false;

    children.updateChildDeviceCreation(index);
    mCreatedMask |= 1 << index;
    return true;
}

// NON_MATCHING: codegen only. The compiler emits its own copy of the
// updateChildDeviceCreation()/created-mask sequence at each call site instead of merging those
// identical tails into one shared block as the original does; the conditions, calls and stored
// values are identical.
void SiteBossCreateIceSplinter::calc_() {
    if (uking::ai::checkASTriggerEvent(mActor, 0x45, nullptr, 0, 0)) {
        mIsTriggered = true;
    } else if (!mIsTriggered) {
        if (isFinishedAS(0, 0))
            setFinished();
        return;
    }

    auto* boss = sead::DynamicCast<uking::act::SiteBoss>(mActor);
    if (!boss) {
        if (isFinishedAS(0, 0))
            setFinished();
        return;
    }

    auto& children = boss->mChildActors;

    switch (*mIgnitionNum_d) {
    case 1:
        if (mCreatedMask & (1 << 0))
            return;
        if (tryCreateChildDevice(children, 0))
            return;
        break;
    case 3:
        if (!(mCreatedMask & (1 << 1)) && tryCreateChildDevice(children, 1))
            return;
        if (!(mCreatedMask & (1 << 2)) && tryCreateChildDevice(children, 2))
            return;
        if (!(mCreatedMask & (1 << 3)) && tryCreateChildDevice(children, 3))
            return;
        break;
    case 5:
        if (!(mCreatedMask & (1 << 4)) && tryCreateChildDevice(children, 4))
            return;
        if (!(mCreatedMask & (1 << 5)) && tryCreateChildDevice(children, 5))
            return;
        if (!(mCreatedMask & (1 << 6)) && tryCreateChildDevice(children, 6))
            return;
        if (!(mCreatedMask & (1 << 7)) && tryCreateChildDevice(children, 7))
            return;
        if (!(mCreatedMask & (1 << 8)) && tryCreateChildDevice(children, 8))
            return;
        break;
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

bool SiteBossCreateIceSplinter::isFinished() const {
    if (mActor->getASList()->invokeSequenceCallback(0x47, nullptr, 0, 0,
                                                    &ksys::as::getASEventForFirstSlot, 0, true))
        return true;

    if (mFlags.isOn(Flag::Finished))
        return true;

    return isFinishedAS(0, 0);
}

}  // namespace uking::action
