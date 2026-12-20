#include "Game/Actor/Camera/Action/actionCameraEventLook.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

CameraEventLook::CameraEventLook(const InitArg& arg) : CameraEventLookBase(arg) {}

// NON_MATCHING: codegen only. CameraEventLookBase's destructor is defined out of line, so this
// build emits a call to it instead of inlining it as the original does; the destruction order is
// identical.
CameraEventLook::~CameraEventLook() = default;

void CameraEventLook::loadEventParamsImpl_() {
    CameraEventLookBase::loadEventParamsImpl_();
    getDynamicParam(&mTargetUniqueName_d, "TargetUniqueName");
}

void CameraEventLook::initLookTarget() {
    mProcLink.reset();
    mProcLink = *ksys::act::getBaseProcLinkForActorOrDummy(mActor);

    if (ksys::evt::Manager::instance()->checkActiveContextEventName("Demo014_0", "Notice_copy")) {
        ksys::act::BaseProcLink* link =
            ksys::evt::Manager::instance()->getBaseProcLinkFromActiveEvent("EventTag", "OpenDoor");
        if (link)
            mProcLink = *link;
    }

    if (!mProcLink.hasProc())
        return;

    mTargetIndex = 0;
    if (ksys::act::findLinkReferenceObj(&mProcLink, "", mTargetUniqueName_d, &mTargetIndex))
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mProcLink, &accessor);

    // The placement name and unique name are gathered for the not-found diagnostic message.
    sead::FixedSafeString<64> name;
    sead::FixedSafeString<64> unique_name;
    ksys::act::getPlacementNameAndUniqueName(accessor, &name, &unique_name);

    sead::FixedSafeString<128> msg;
    if (!mTargetUniqueName_d.isEmpty())
        msg.appendWithFormat("(ユニーク名：%s)", mTargetUniqueName_d.cstr());
}

void CameraEventLook::getLookTargetMtx(sead::Matrix34f* mtx) {
    s32 index = mTargetIndex;
    ksys::map::Object* obj =
        ksys::act::findLinkReferenceObj(&mProcLink, "", mTargetUniqueName_d, &index);
    if (!obj)
        return;

    if (auto* actor = obj->tryGetActor(false)) {
        uking::act::tryGetActorMtxForCamera(actor, mtx);
        return;
    }

    ksys::act::getMapObjectMtx(obj, mtx);
}

}  // namespace uking::action
