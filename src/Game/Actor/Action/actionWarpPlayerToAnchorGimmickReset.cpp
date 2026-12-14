#include "Game/Actor/Action/actionWarpPlayerToAnchorGimmickReset.h"

#include <resource/seadResource.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/AutoPlacement/MapStaticLoadMgr.h"
#include "Game/Scene/Resetter.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/World/worldManager.h"

namespace uking::action {

WarpPlayerToAnchorGimmickReset::WarpPlayerToAnchorGimmickReset(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

WarpPlayerToAnchorGimmickReset::~WarpPlayerToAnchorGimmickReset() = default;

bool WarpPlayerToAnchorGimmickReset::init_(sead::Heap* heap) {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);

    if (accessor.hasProc())
        mScale.set(act::getActorScale(&accessor));
    else
        mScale = sead::Vector3f(1, 1, 1);

    mResetFinished = false;
    mFrameCount = 0;
    return true;
}

// NON_MATCHING: codegen only. The anchor search loop is lowered with its bound check at the bottom
// of the body plus a peeled check for the empty case, instead of a bound check at the top; this
// also makes the stack frame slightly larger. The values computed and the control flow are
// identical.
void WarpPlayerToAnchorGimmickReset::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!Resetter::instance())
        return setFailed();

    ksys::res::Handle* handle = MapStaticLoadMgr::getMapStaticMubin(StageInfo::getCurrentMapType());
    if (!handle || !handle->isSuccess())
        return setFailed();

    sead::DirectResource* resource = handle->getResource();
    if (!sead::IsDerivedFrom<sead::DirectResource>(resource))
        return setFailed();

    al::ByamlIter iter(resource->getRawData());
    if (!iter.isValid())
        return setFailed();

    al::ByamlIter anchor_iter;
    if (!iter.tryGetIterByKey(&anchor_iter, mAnchorName_m.cstr()))
        return setFailed();

    sead::Vector3f translate = sead::Vector3f::zero;
    sead::Vector3f rotate = sead::Vector3f::zero;

    al::ByamlIter entry;
    const char* name = nullptr;
    bool found = false;
    const s32 size = anchor_iter.getSize();
    for (s32 i = 0; i < size; ++i) {
        if (!anchor_iter.tryGetIterByIndex(&entry, i))
            continue;

        if (entry.tryGetStringByKey(&name, "UniqueName") &&
            sead::SafeString(name) == mAnchorUniqueName_m) {
            found = true;
            break;
        }

        if (entry.tryGetStringByKey(&name, "PosName") &&
            sead::SafeString(name) == mAnchorUniqueName_m) {
            found = true;
            break;
        }
    }

    if (!found)
        return setFailed();

    if (!al::tryGetByamlV3f(&translate, entry, "Translate"))
        return setFailed();

    if (!al::tryGetByamlV3f(&rotate, entry, "Rotate"))
        rotate.set(0, 0, 0);

    if (!Resetter::instance()->requestWarpResetToPos(0, 1, translate, rotate, mScale, "", false))
        return setFailed();

    ksys::map::PlacementMgr* placement_mgr = ksys::map::PlacementMgr::instance();
    placement_mgr->mWarpPlayerPosFrames = 1;
    placement_mgr->mWarpPlayerPos = translate;
}

void WarpPlayerToAnchorGimmickReset::leave_() {
    ksys::act::ai::Action::leave_();
}

void WarpPlayerToAnchorGimmickReset::loadParams_() {
    getStaticParam(&mWaitFrameAfterReset_s, "WaitFrameAfterReset");
    getMapUnitParam(&mAnchorName_m, "AnchorName");
    getMapUnitParam(&mAnchorUniqueName_m, "AnchorUniqueName");
}

void WarpPlayerToAnchorGimmickReset::calc_() {
    if (isFinished())
        return;

    if (isFailed())
        return;

    if (mFrameCount > 0.0f) {
        if (mFrameCount > *mWaitFrameAfterReset_s)
            setFinished();
        mFrameCount += 1.0f;
    } else {
        if (!mResetFinished) {
            Resetter* resetter = Resetter::instance();
            if (!resetter) {
                setFailed();
                return;
            }

            if (!resetter->finishedReset())
                return;

            mResetFinished = true;
            return;
        }

        if (!(ksys::world::Manager::instance()->getWeatherMgr()->mWeatherStrength >= 1.0f))
            return;

        mFrameCount += 1.0f;
    }
}

}  // namespace uking::action
