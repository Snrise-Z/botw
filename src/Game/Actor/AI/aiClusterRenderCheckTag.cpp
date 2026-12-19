#include "Game/Actor/AI/aiClusterRenderCheckTag.h"

#include <gsys/gsysModelUnitCallbackArg.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::ai {

ClusterRenderCheckTag::ClusterRenderCheckTag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ClusterRenderCheckTag::~ClusterRenderCheckTag() = default;

bool ClusterRenderCheckTag::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ClusterRenderCheckTag::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("オフ");
    mIsVisible = false;
    mCallback.bind(this, &ClusterRenderCheckTag::checkVisible_);
    mFlags.set(Flag::Changeable);
}

// NON_MATCHING: the compiler schedules the scale load later and merges the position stores into
// a pair; the call to the not-yet-decompiled PlacementMgr method also goes through a stub.
void ClusterRenderCheckTag::calc_() {
    auto* actor = getActor();
    const sead::Vector3f pos = actor->getMtx().getTranslation();

    if (auto* placement = ksys::map::PlacementMgr::instance())
        placement->requestClusteredRendererDraw(pos, actor->getScale().x, &mCallback);

    if (!mIsVisible) {
        actor->refreshState();
        if (!mIsVisible)
            return;
    }

    if (!isCurrentChild("オン"))
        changeChild("オン");
}

void ClusterRenderCheckTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool ClusterRenderCheckTag::checkVisible_(const gsys::ModelUnitCallbackArg& arg) {
    if (arg.mIsVisible)
        return !mIsVisible;

    mIsVisible = true;
    return false;
}

void ClusterRenderCheckTag::loadParams_() {}

}  // namespace uking::ai
