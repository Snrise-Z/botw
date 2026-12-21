#include "Game/Actor/AI/aiWolfLinkGoToTarget.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWolfLink.h"

namespace uking::ai {

WolfLinkGoToTarget::WolfLinkGoToTarget(const InitArg& arg) : HorseFollow(arg), mWolfLink(nullptr) {}

WolfLinkGoToTarget::~WolfLinkGoToTarget() = default;

bool WolfLinkGoToTarget::init_(sead::Heap* heap) {
    if (!HorseFollow::init_(heap))
        return false;

    mWolfLink = sead::DynamicCast<uking::act::WolfLink>(getActor());
    return mWolfLink != nullptr;
}

void WolfLinkGoToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseFollow::enter_(params);
}

void WolfLinkGoToTarget::calc_() {
    if (isFinished() || isFailed())
        return;

    sead::Vector3f pos;
    if (!isCurrentChild("崖である") && !uking::act::isNavMeshFrontClear(&pos, -1.0f, mWolfLink)) {
        changeChild("崖である");
        return;
    }

    if (isCurrentChild("崖である")) {
        auto* child = getCurrentChild();
        if (!child)
            return;

        if (!child->isFinished() && !child->isFailed())
            return;

        if (child->isFailed()) {
            setFailed();
            return;
        }
    }

    HorseFollow::calc_();
}

void WolfLinkGoToTarget::leave_() {
    HorseFollow::leave_();
}

void WolfLinkGoToTarget::loadParams_() {
    HorseFollow::loadParams_();
}

}  // namespace uking::ai
