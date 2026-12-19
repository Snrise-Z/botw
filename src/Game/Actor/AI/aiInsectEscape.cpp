#include "Game/Actor/AI/aiInsectEscape.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

InsectEscape::InsectEscape(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

InsectEscape::~InsectEscape() = default;

bool InsectEscape::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void InsectEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToEscapeMoveChild();
}

void InsectEscape::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: codegen only. This compiler keeps the actor position in floating-point registers
// for the direction computation and groups the stores of the two position vectors, whereas the
// original copies the position through integer registers and interleaves the stores; the order of
// the two stores of the normalized direction vector also differs. The stored positions and the
// direction that is passed on are identical.
void InsectEscape::changeToEscapeMoveChild() {
    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    mMoveAwayFromPos = pos;
    mEscapeTargetPos = pos;

    sead::Vector3f dir;
    dir.set(pos.x - mTargetPos_d->x, 0.0f, pos.z - mTargetPos_d->z);
    dir.normalize();

    calcEscapeTargetPos(dir, *mRunAwayDistanceMax_s);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mEscapeTargetPos, "TargetPos", -1);
    pack.addVec3(mMoveAwayFromPos, "MoveAwayFromPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: codegen only. The original materialises the "reached the water surface" boolean
// with a conditional-set and a dead re-test of the constant written by the not-in-water branch;
// this compiler folds the test into a single conditional branch. The branches taken and the values
// computed are identical.
void InsectEscape::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        setFinished();
        return;
    }
    // The original also queries the child's changeable state and ignores the result.
    child->isChangeable();

    bool reached_surface;
    if (mActor->getInWater()) {
        const f32 y_w = mActor->getMtx().getTranslation().y;
        reached_surface = mActor->getWaterSurfaceY() - y_w < 0.1f;
    } else {
        reached_surface = true;
    }

    if (!reached_surface)
        return;

    if (*mInWater_s)
        setFinished();
}

void InsectEscape::loadParams_() {
    getStaticParam(&mRunAwayDistanceMax_s, "RunAwayDistanceMax");
    getStaticParam(&mRunAwayDistanceMin_s, "RunAwayDistanceMin");
    getStaticParam(&mRunAwayHeightOffset_s, "RunAwayHeightOffset");
    getStaticParam(&mAllowRandAngleVertical_s, "AllowRandAngleVertical");
    getStaticParam(&mAllowRandAngleHorizontal_s, "AllowRandAngleHorizontal");
    getStaticParam(&mInWater_s, "InWater");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
