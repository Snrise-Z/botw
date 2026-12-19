#include "Game/Actor/AI/aiPriestBossSlowWarpMove.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PriestBossSlowWarpMove::PriestBossSlowWarpMove(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PriestBossSlowWarpMove::~PriestBossSlowWarpMove() = default;

bool PriestBossSlowWarpMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The stage index and the addresses of the interpolated
// vectors are kept in a different set of registers than in the original, and the coordinate
// subtractions of the two later stages are scheduled after their address computations instead of
// before them. The computed values, every store and the order of the calls are identical.
void PriestBossSlowWarpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsFirstTurn = false;

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);

    const sead::Matrix34f& actor_mtx = mActor->getMtx();
    const sead::Vector3f up = actor_mtx.getBase(1);
    const sead::Vector3f forward = actor_mtx.getBase(2);

    const sead::Vector3f* const after_image0_pos = mAfterImage0Pos_d;
    const sead::Vector3f* const after_image1_pos = mAfterImage1Pos_d;

    const f32 frame = *mCurrentFrame_d;
    const f32 after_image0_frame = *mAfterImage0AppearFrame_s;
    const f32 after_image1_frame = *mAfterImage1AppearFrame_s;

    // The warp runs through three segments: to the first after-image position, then to the second
    // one, and finally to the destination. Each segment is interpolated on its own.
    s32 stage;
    sead::Vector3f from;
    sead::Vector3f to;
    f32 t;
    if (frame < after_image0_frame) {
        stage = 0;
        from = actor_mtx.getTranslation();
        to = *after_image0_pos;
        t = frame / after_image0_frame;
    } else if (frame < after_image1_frame) {
        stage = 1;
        from = *after_image0_pos;
        to = *after_image1_pos;
        t = (frame - after_image0_frame) / (after_image1_frame - after_image0_frame);
    } else {
        stage = 2;
        from = *after_image1_pos;
        to = *mMoveDstPos_d;
        t = (frame - after_image1_frame) / (*mAppearFrame_s - after_image1_frame);
    }

    mStage = stage;

    sead::Vector3f dir = to - from;
    const f32 dist = dir.normalize();
    const sead::Vector3f pos = from + dir * (sead::Mathf::min(t, 1.0f) * dist);

    // The boss faces the position it still has to reach.
    sead::Vector3f to_dir = to - pos;
    to_dir.y = 0.0f;
    to_dir.normalize();
    if (to_dir.isNan() || to_dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        to_dir = forward;

    sead::Vector3f right = sead::Vector3f::ey.cross(to_dir);
    right.normalize();

    // Place the character controller on the interpolated position, keeping the boss' up axis.
    {
        sead::Matrix34f mtx;
        mtx.setBase(0, right);
        mtx.setBase(1, up);
        mtx.setBase(2, to_dir);
        mtx.setTranslation(pos);
        cc->setMtxForWarp(mtx);
    }

    // Remember the stage positions so that calc_ can follow up with the next stage.
    mStagePositions[0] = *mAfterImage0Pos_d;
    mStagePositions[1] = *mAfterImage1Pos_d;
    mStagePositions[2] = *mMoveDstPos_d;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mStagePositions[mStage], "TargetPos", -1);
    if (*mTurnFirst_s) {
        mIsFirstTurn = true;
        changeChild("回転", &pack);
    } else {
        changeChild("移動", &pack);
    }
}

void PriestBossSlowWarpMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference. The stage checks are laid out in a different order; the
// original shares a single increment of the stage index while ours breaks it up into the two
// possible values, and the index of the following stage is spilled to a different stack slot.
// The logic, the values and the calls are identical.
void PriestBossSlowWarpMove::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetCenterPos(mActor), "TargetPos", -1);
            changeChild("回転", &pack);
        } else if (isCurrentChild("回転")) {
            if (mStage == 0) {
                if (mIsFirstTurn)
                    mIsFirstTurn = false;
                else
                    ++mStage;
            } else if (mStage == 1) {
                ++mStage;
            } else if (mStage == 2) {
                setFinished();
                return;
            }

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mStagePositions[mStage], "TargetPos", -1);
            changeChild("移動", &pack);
        }
    }

    if (isCurrentChild("回転")) {
        const sead::Vector3f target =
            mStage < 2 && mActor->getASList()->invokeSequenceCallback(
                              0x34, nullptr, 0, 0, &ksys::as::getASEventForFourthSlot, 0, true) ?
                mStagePositions[mStage + 1] :
                *getEnemyTargetCenterPos(mActor);
        child->setDynamicParam(target, "TargetPos");
    }
}

void PriestBossSlowWarpMove::loadParams_() {
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getStaticParam(&mTurnFirst_s, "TurnFirst");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

}  // namespace uking::ai
