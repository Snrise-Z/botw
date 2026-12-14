#include "Game/Actor/AI/aiRailMoveRemainsBGCamera.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Scene/gameStageInfo.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/System/StagePreActorCache.h"

namespace uking::ai {

RailMoveRemainsBGCamera::RailMoveRemainsBGCamera(const InitArg& arg) : RailMoveRemains(arg) {}

// NON_MATCHING: the compiler omits the store of this class's vtable pointer at the start of the
// destructor (the base destructors are all dispatched statically), so both destructors are
// shorter than the original ones.
RailMoveRemainsBGCamera::~RailMoveRemainsBGCamera() = default;

bool RailMoveRemainsBGCamera::init_(sead::Heap* heap) {
    return RailMoveRemains::init_(heap);
}

void RailMoveRemainsBGCamera::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::SafeString& map_name = uking::StageInfo::getCurrentMapName();
    const s32 dungeon_type = act::getMainFieldDungeonType(map_name);

    act::placeActorAtRemainsBGCameraRailStart(getActor(), dungeon_type,
                                              act::findBGCameraRailForDivineBeast(dungeon_type),
                                              *mIsAllowRotAxisX_s);

    RailMoveRemains::enter_(params);
}

void RailMoveRemainsBGCamera::calc_() {
    RailMoveRemains::calc_();
}

void RailMoveRemainsBGCamera::leave_() {
    RailMoveRemains::leave_();
}

void RailMoveRemainsBGCamera::loadParams_() {
    RailMoveRemains::loadParams_();
    getStaticParam(&mIsAllowRotAxisX_s, "IsAllowRotAxisX");
    getStaticParam(&mDungeonName_s, "DungeonName");
    getStaticParam(&mRailName_s, "RailName");
}

ksys::map::Rail* RailMoveRemainsBGCamera::getRail() {
    const sead::SafeString map_name = uking::StageInfo::getCurrentMapName();
    if (map_name.findIndex(mDungeonName_s) == -1)
        return nullptr;

    return ksys::StagePreActorCache::instance()->getPlacement18()->getRail(mRailName_s);
}

ksys::map::RailMover* RailMoveRemainsBGCamera::getRailMover() {
    return &mRailMover;
}

}  // namespace uking::ai
