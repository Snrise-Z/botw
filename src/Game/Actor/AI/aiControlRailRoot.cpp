#include "Game/Actor/AI/aiControlRailRoot.h"

#include "Game/Actor/AI/aiRailMoveTarget.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::ai {

ControlRailRoot::ControlRailRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ControlRailRoot::~ControlRailRoot() = default;

bool ControlRailRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ControlRailRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void ControlRailRoot::startRailAtPosForward(ksys::map::Rail* rail, f32 progress) {
    mRailMover.setRail(rail ? rail : getRail(), progress);
    mRailMover.setDirection(1);
}

bool ControlRailRoot::reenter_(ksys::act::ai::ActionBase* other, bool skip_enter) {
    if (!ksys::act::ai::Ai::reenter_(other, true))
        return false;
    auto* previous = sead::DynamicCast<ControlRailRoot>(other);
    if (!previous)
        return false;
    mRailMover.setRail(previous->mRailMover.getRail(), previous->mRailMover.getProgress());
    return true;
}

inline sead::Vector3f ControlRailRoot::calcFrontDir() const {
    auto dir = mActor->getMtx().getTranslation();
    dir -= mRailMover.getCurrentPosition();
    dir.normalize();
    return dir;
}

void ControlRailRoot::changeToMove() {
    const auto front_dir = calcFrontDir();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(mRailMover.getCurrentPosition(), "TargetPos", -1);
    params.addVec3(mRailMover.getCurrentPosition(), "DynTargetPos", -1);
    params.addVec3(mActor->getMtx().getTranslation(), "DynStartPos", -1);
    params.addVec3(front_dir, "FrontDir", -1);
    changeChild("移動", &params);
}

void ControlRailRoot::changeToMoveToStopPoint() {
    sead::Vector3f start;
    sead::Vector3f target;
    calcRailStopApproach(mRailMover, RailStopMode::Truncate, &target, &start);
    const auto front_dir = calcFrontDir();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target, "TargetPos", -1);
    params.addVec3(target, "DynTargetPos", -1);
    params.addVec3(start, "DynStartPos", -1);
    params.addVec3(front_dir, "FrontDir", -1);
    changeChild("停止点移動", &params);
}

void ControlRailRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ControlRailRoot::loadParams_() {}

static ksys::map::Rail* findRailByNameOrNearestJunction(const sead::SafeString& name,
                                                        const sead::Vector3f& pos,
                                                        const sead::Vector2f& range) {
    auto* placement = ksys::map::PlacementMgr::instance();
    if (!name.isEmpty())
        return placement->findRailByUniqueName(name, pos);
    const auto* point = placement->findNearestRailPoint(pos, s32(range.x), s32(range.y));
    return point ? point->getJunctionRail() : nullptr;
}

// NON_MATCHING: The range is converted to integers only on the nearest-point path.
// The unique-name lookup consumes neither component.
void ControlRailRoot::setRailByNameOrNearestJunction(const sead::SafeString& name,
                                                     const sead::Vector2f& range, f32 progress) {
    auto* rail = findRailByNameOrNearestJunction(name, mActor->getMtx().getTranslation(), range);
    if (!rail)
        return;

    if (progress < 0.0f)
        progress = rail->getNearestProgress(mActor->getMtx().getTranslation(), 0.2f, -0.0f, false);
    startRailAtPosForward(rail, sead::Mathf::max(0.0f, progress));
}

inline const ksys::map::RailConnectablePoint*
ControlRailRoot::ControlRailMover::getPoint(s32 index) const {
    const auto* rail = getRail();
    return static_cast<const ksys::map::RailConnectablePoint*>(rail->getPoint(index));
}

inline const ksys::map::RailConnectablePoint*
ControlRailRoot::ControlRailMover::getLastPoint() const {
    const auto* rail = getRail();
    return static_cast<const ksys::map::RailConnectablePoint*>(
        rail->getPoint(rail->getNumPoints() - 1));
}

static ksys::map::Rail* getFirstJunctionRail(const ksys::map::RailConnectablePoint* point) {
    const auto* junctions = point->getJunctionPoint();
    if (!junctions || !junctions[0])
        return nullptr;
    // A linked point belongs to the rail that supplied it during junction resolution.
    auto* rail = junctions[0]->getJunctionRail();
    return rail->getNumPoints() < 0 ? nullptr : rail;
}

// NON_MATCHING: The null-rail and negative-count tests are combined into one boolean
// instead of branching separately.
bool ControlRailRoot::isAtRailEndWithoutJunction(f32 margin) const {
    if (mRailMover.isClosed())
        return false;
    if (mRailMover.getProgress() >= mRailMover.getRail()->getNumPoints() - margin) {
        const auto* point = mRailMover.getLastPoint();
        return point && !getFirstJunctionRail(point);
    }
    return false;
}

bool ControlRailRoot::switchToJunctionRailAtEnd(f32 progress) {
    const auto* point = mRailMover.getLastPoint();
    if (!point)
        return false;
    auto* rail = getFirstJunctionRail(point);
    if (!rail)
        return false;
    mRailMover.setRail(rail, progress);
    return true;
}

bool ControlRailRoot::switchToJunctionRailAtStart(f32 progress) {
    if (!mRailMover.getRail())
        return false;
    const auto* point = mRailMover.getPoint(0);
    if (!point)
        return false;
    auto* rail = getFirstJunctionRail(point);
    if (!rail)
        return false;
    mRailMover.setRail(rail, progress);
    return true;
}

bool ControlRailRoot::setRailPosition(f32 progress) {
    if (!mRailMover.getRail())
        return false;
    mRailMover.setRail(mRailMover.getRail(), progress);
    return true;
}

void ControlRailRoot::changeToStop(f32 wait_frame) {
    sead::Vector3f target;
    calcRailStopPos(mRailMover, RailStopMode::Truncate, &target);
    const auto front_dir = calcFrontDir();
    ksys::act::ai::InlineParamPack params;
    params.addVec3(target, "DynStopPos", -1);
    params.addFloat(wait_frame, "DynStopTime", -1);
    params.addVec3(target, "TargetPos", -1);
    params.addVec3(front_dir, "FrontDir", -1);
    changeChild("停止", &params);
}

ksys::map::Rail* ControlRailRoot::getRail() {
    return mActor->getRail(0);
}

bool ControlRailRoot::findNearestRailPosition(f32* progress, sead::Vector3f* rail_pos,
                                              const sead::Vector3f& pos) const {
    const auto* rail = mRailMover.getRail();
    if (!rail)
        return false;
    const f32 nearest = rail->getNearestProgress(pos, 0.2f, -0.0f, false);
    if (progress)
        *progress = nearest;
    if (rail_pos)
        rail->calcTranslate(rail_pos, nearest);
    return true;
}

void ControlRailRoot::changeToStopAndFail() {
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    ksys::act::ai::InlineParamPack params;
    params.addVec3(pos, "DynStopPos", -1);
    params.addFloat(9999.0f, "DynStopTime", -1);
    changeChild("停止", &params);
    setFailed();
}

void ControlRailRoot::onReachRailPoint() {
    changeToStop(mRailMover.getRail()->getPointWaitFrame(s32(mRailMover.getProgress())));
}

bool ControlRailRoot::shouldTurnBackAtRailEnd() {
    return false;
}

}  // namespace uking::ai
