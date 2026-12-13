#include "Game/Actor/Action/actionWarpToStaticAnchor.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include <resource/seadResource.h>

#include "Game/AutoPlacement/MapStaticLoadMgr.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"

namespace uking::action {

WarpToStaticAnchor::WarpToStaticAnchor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpToStaticAnchor::~WarpToStaticAnchor() = default;

bool WarpToStaticAnchor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool WarpToStaticAnchor::oneShot_() {
    ksys::res::Handle* handle = MapStaticLoadMgr::getMapStaticMubin(StageInfo::getCurrentMapType());
    if (!handle || !handle->isSuccess())
        return false;

    sead::DirectResource* resource = handle->getResource();
    if (!sead::IsDerivedFrom<sead::DirectResource>(resource))
        return false;

    al::ByamlIter iter(resource->getRawData());
    if (!iter.isValid())
        return false;

    al::ByamlIter anchor_iter;
    if (!iter.tryGetIterByKey(&anchor_iter, mAnchorName_d.cstr()))
        return false;

    const s32 size = anchor_iter.getSize();
    for (s32 i = 0; i < size; ++i) {
        al::ByamlIter entry;
        if (!anchor_iter.tryGetIterByIndex(&entry, i))
            continue;

        const char* name = nullptr;
        bool found =
            entry.tryGetStringByKey(&name, "UniqueName") && sead::SafeString(name) == mUniqueName_d;
        if (!found)
            found = entry.tryGetStringByKey(&name, "PosName") &&
                    sead::SafeString(name) == mUniqueName_d;
        if (!found)
            continue;

        sead::Vector3f translate;
        if (!al::tryGetByamlV3f(&translate, entry, "Translate"))
            return false;

        sead::Vector3f rotate;
        if (al::tryGetByamlV3f(&rotate, entry, "Rotate")) {
            rotate.x = sead::Mathf::deg2rad(rotate.x);
            rotate.y = sead::Mathf::deg2rad(rotate.y);
            rotate.z = sead::Mathf::deg2rad(rotate.z);
        } else {
            rotate.set(0, 0, 0);
        }

        sead::Matrix34f mtx;
        mtx.makeRT(rotate, translate);
        mActor->setMtx(mtx, false, true);
        return true;
    }

    return false;
}

void WarpToStaticAnchor::loadParams_() {
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

}  // namespace uking::action
