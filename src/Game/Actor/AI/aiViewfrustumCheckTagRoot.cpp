#include "Game/Actor/AI/aiViewfrustumCheckTagRoot.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

ViewfrustumCheckTagRoot::ViewfrustumCheckTagRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ViewfrustumCheckTagRoot::~ViewfrustumCheckTagRoot() = default;

bool ViewfrustumCheckTagRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ViewfrustumCheckTagRoot::enter_(ksys::act::ai::InlineParamPack*) {
    auto* actor = getActor();
    if (!actor)
        return;

    mHasBasicSigLink = actor->hasPlacementLinkForBasicSig();
    if (mHasBasicSigLink && !actor->checkBasicSig()) {
        changeChild("Off");
        return;
    }
    changeChild(shouldTurnOn() ? "On" : "Off");
}

bool ViewfrustumCheckTagRoot::shouldTurnOn() const {
    if (visibilityCheckMaybe(getActor()->getMtx().getTranslation(), getActor()->getScale().x))
        return true;

    if (*mAllwaysOnDisFromPlayer_m != -1.0f) {
        const auto pos = getActor()->getMtx().getTranslation();
        const auto& player = act::getPlayerPosition();
        if (sead::Vector2f(pos.x - player.x, pos.z - player.z).length() <
            *mAllwaysOnDisFromPlayer_m)
            return true;
    }
    return isInCameraViewAngle();
}

// NON_MATCHING: the disabled-angle branch returns separately and the final comparison yields
// a boolean directly instead of branching to shared true and false returns.
bool ViewfrustumCheckTagRoot::isInCameraViewAngle() const {
    if (*mAllwaysOnCamDir_m == -1.0f)
        return false;

    sead::Vector3f pos, look;
    cam::getCameraPositionMaybe(&pos);
    cam::getCameraLookVectorMaybe(&look);
    auto dir = getActor()->getMtx().getTranslation() - pos;
    dir.y = 0.0f;
    look.y = 0.0f;
    const f32 dot = dir.dot(look);
    const f32 angle = sead::Mathf::atan2(dir.cross(look).length(), dot);
    return angle < sead::Mathf::deg2rad(*mAllwaysOnCamDir_m);
}

void ViewfrustumCheckTagRoot::calc_() {
    auto* actor = getActor();
    auto* child = getCurrentChild();
    if (!actor || !child)
        return;

    actor->refreshState();
    if ((!mHasBasicSigLink || actor->checkBasicSig()) && shouldTurnOn()) {
        if (isCurrentChild("Off"))
            changeChild("On");
    } else if (isCurrentChild("On")) {
        changeChild("Off");
    }
}

void ViewfrustumCheckTagRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ViewfrustumCheckTagRoot::loadParams_() {
    getMapUnitParam(&mAllwaysOnDisFromPlayer_m, "AllwaysOnDisFromPlayer");
    getMapUnitParam(&mAllwaysOnCamDir_m, "AllwaysOnCamDir");
}

}  // namespace uking::ai
