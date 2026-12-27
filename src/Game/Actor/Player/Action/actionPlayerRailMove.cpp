#include "Game/Actor/Player/Action/actionPlayerRailMove.h"

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::action {

PlayerRailMove::PlayerRailMove(const InitArg& arg) : PlayerGuidedMove(arg) {}

PlayerRailMove::~PlayerRailMove() = default;

void PlayerRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rail = ksys::map::PlacementMgr::instance()->mPlacement18->getRail(mRailName_d);
    if (!rail) {
        setFailed();
        return;
    }

    mRailMover.setRail(rail, 0.0f);
    mRailMover.advance(static_cast<act::Player*>(mActor)->mWaterFallEndDistance * 0.5f);
    mTargetPos =
        mRailMover.getCurrentPosition() - static_cast<act::Player*>(mActor)->mWaterFallBasePos;
    PlayerGuidedMove::enter_(params);
}

// As in PlayerGuidedMove, leaving the action does not require any cleanup.
void PlayerRailMove::leave_() {}

void PlayerRailMove::loadParams_() {
    PlayerGuidedMove::loadParams_();
    getDynamicParam(&mRailName_d, "RailName");
}

// NON_MATCHING: This build keeps the address of the actor field in a saved register and places
// the no-rail return before the distance check. The actor is reloaded at the same points.
void PlayerRailMove::calc_() {
    if (!mRailMover.hasRail())
        return;

    if (!mRailMover.isAtEnd()) {
        const auto delta =
            mRailMover.getCurrentPosition() - static_cast<act::Player*>(mActor)->mWaterFallBasePos;
        const f32 distance = sead::Vector2f(delta.x, delta.z).length();
        const f32 threshold = static_cast<act::Player*>(mActor)->mWaterFallEndDistance;
        if (distance < threshold) {
            mRailMover.advance(threshold * 0.5f);
            mFramesAtTarget = 0;
        }
    }

    mTargetPos =
        mRailMover.getCurrentPosition() - static_cast<act::Player*>(mActor)->mWaterFallBasePos;
    if (mRailMover.isAtEnd()) {
        // Finish when the player has passed the end of the last segment.
        const auto& current = mRailMover.getCurrentPosition();
        const auto& start = mRailMover.getPosition();
        if ((current - start).dot(mTargetPos) < 0.0f) {
            finishGuidedMove();
            static_cast<act::Player*>(mActor)->actionCommon();
            return;
        }
    }
    PlayerGuidedMove::calc_();
}

bool PlayerRailMove::getTargetPos(sead::Vector3f* pos) {
    pos->set(mRailMover.getCurrentPosition());
    return true;
}

bool PlayerRailMove::isChangeable() const {
    return false;
}

}  // namespace uking::action
