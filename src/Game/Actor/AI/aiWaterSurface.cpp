#include "Game/Actor/AI/aiWaterSurface.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace {

/// The water level is considered to have reached its target once the remaining distance falls
/// below this value.
constexpr f32 cReachedDistance = 0.05f;

}  // namespace

WaterSurface::WaterSurface(const InitArg& arg) : WaterSurfaceBase(arg) {}

WaterSurface::~WaterSurface() = default;

bool WaterSurface::init_(sead::Heap* heap) {
    return WaterSurfaceBase::init_(heap);
}

void WaterSurface::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterSurfaceBase::enter_(params);
    initWaterLevelState();
}

void WaterSurface::calc_() {
    WaterSurfaceBase::calc_();
    updateWaterLevelState();
}

// NON_MATCHING: pure codegen difference. The second signal check is emitted as a tail call
// instead of merging both checks into a single returned value; the result is identical.
bool WaterSurface::checkLinkTagSignal() const {
    auto* actor = getActor();
    switch (*mLinkTagType_s) {
    case 0:
        return actor->checkBasicSig();
    case 1:
        return actor->checkAxisYSignal() || actor->checkNAxisYSignal();
    default:
        return false;
    }
}

// NON_MATCHING: pure codegen difference. The actor pointer is reloaded instead of being kept
// live across the inline parameter pack construction, the raised target position is
// re-materialised on the stack and the saved registers are assigned differently; the position
// that is computed, the parameters passed to the child and the returned value are identical.
bool WaterSurface::changeToWaterLevelChange() {
    ksys::act::ai::InlineParamPack params;

    sead::Vector3f target_pos = mHomePos;
    target_pos.y += *mRiseLength_m;

    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    if ((target_pos - actor_pos).length() < cReachedDistance)
        return false;

    params.addVec3(target_pos, "TargetPos", -1);
    params.addFloat(*mRiseSpeed_m, "Speed", -1);
    changeChild("水位変更", &params);
    startMoveSound();
    return true;
}

// NON_MATCHING: pure codegen difference. The actor pointer is reloaded instead of being kept
// live across the inline parameter pack construction, the vector components are loaded in a
// different order and the saved registers are assigned differently; the distance that is
// computed, the parameters passed to the child and the returned value are identical.
bool WaterSurface::changeToWaterLevelRestore() {
    ksys::act::ai::InlineParamPack params;

    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    if ((mHomePos - actor_pos).length() < cReachedDistance)
        return false;

    params.addVec3(mHomePos, "TargetPos", -1);
    params.addFloat(*mRiseSpeed_m, "Speed", -1);
    changeChild("水位戻し", &params);
    startMoveSound();
    return true;
}

void WaterSurface::changeToWait() {
    changeChild("待機", nullptr);
    stopMoveSound();
}

// NON_MATCHING: pure codegen difference. The link tag type comparisons are emitted in a
// different block order (the axis-Y type is tested before the basic signal type), which also
// changes the branch chain between the blocks; the calls, their order and the child that is
// selected are identical.
void WaterSurface::initWaterLevelState() {
    auto* actor = getActor();
    bool has_link = false;
    switch (*mLinkTagType_s) {
    case 0:
        has_link = actor->hasPlacementLinkForBasicSig();
        break;
    case 1:
        has_link =
            actor->hasPlacementLinkWithTypeAxisY() || actor->hasPlacementLinkWithTypeNAxisY();
        break;
    }

    if (has_link) {
        if (checkLinkTagSignal()) {
            if (changeToWaterLevelChange())
                return;
        } else if (changeToWaterLevelRestore()) {
            return;
        }
    }
    changeToWait();
}

// NON_MATCHING: pure codegen difference. The link tag type comparisons are emitted in a
// different block order and the result of the basic signal check is merged into the common
// exit block instead of having its own block; the calls, their order and the resulting child
// transitions are identical.
void WaterSurface::updateWaterLevelState() {
    auto* actor = getActor();
    bool has_link = false;
    switch (*mLinkTagType_s) {
    case 0:
        has_link = actor->hasPlacementLinkForBasicSig();
        break;
    case 1:
        has_link =
            actor->hasPlacementLinkWithTypeAxisY() || actor->hasPlacementLinkWithTypeNAxisY();
        break;
    }

    const bool is_signal_on = has_link && checkLinkTagSignal();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        changeToWait();
        return;
    }

    if (is_signal_on) {
        if (!isCurrentChild("水位変更"))
            changeToWaterLevelChange();
    } else if (!isCurrentChild("水位戻し")) {
        changeToWaterLevelRestore();
    }
}

void WaterSurface::leave_() {
    stopMoveSound();
    WaterSurfaceBase::leave_();
}

void WaterSurface::loadParams_() {
    WaterSurfaceBase::loadParams_();
    getStaticParam(&mLinkTagType_s, "LinkTagType");
    getMapUnitParam(&mRiseLength_m, "RiseLength");
    getMapUnitParam(&mRiseSpeed_m, "RiseSpeed");
}

}  // namespace uking::ai
