#include "Game/Actor/Action/actionRailMove.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapPlacement18.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::action {

RailMove::RailMove(const InitArg& arg) : DestPointMoveBase(arg) {}

RailMove::~RailMove() = default;

bool RailMove::init_(sead::Heap* heap) {
    return DestPointMoveBase::init_(heap);
}

void RailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* rail = ksys::map::PlacementMgr::instance()->mPlacement18->getRail(mRailName_d);
    if (!rail) {
        setFailed();
        return;
    }

    mRailMover.setRail(rail, 0.0f);
    mRailMover.advance(0.5f);
    mMoveDir = mRailMover.getCurrentPosition() - mActor->getMtx().getTranslation();
    DestPointMoveBase::enter_(params);
}

void RailMove::leave_() {
    DestPointMoveBase::leave_();
}

void RailMove::loadParams_() {
    DestPointMoveBase::loadParams_();
    getDynamicParam(&mRailName_d, "RailName");
}

void RailMove::calc_() {
    DestPointMoveBase::calc_();
}

void RailMove::updateMoveDir() {
    if (!mRailMover.hasRail())
        return;

    const auto delta = mRailMover.getCurrentPosition() - mActor->getMtx().getTranslation();
    if (sead::Vector2f(delta.x, delta.z).length() < 1.0f)
        mRailMover.advance(0.5f);
    mMoveDir = mRailMover.getCurrentPosition() - mActor->getMtx().getTranslation();
}

}  // namespace uking::action
