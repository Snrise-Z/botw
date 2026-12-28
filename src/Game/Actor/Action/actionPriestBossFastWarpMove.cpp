#include "Game/Actor/Action/actionPriestBossFastWarpMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

PriestBossFastWarpMove::PriestBossFastWarpMove(const InitArg& arg) : PriestBossCloneFastWarp(arg) {}

PriestBossFastWarpMove::~PriestBossFastWarpMove() = default;

bool PriestBossFastWarpMove::isFinished() const {
    return mFrameTimer.value >= *mAppearFrame_s || PriestBossCloneFastWarp::isFinished();
}

// NON_MATCHING: The original also clears an unused fifth argument to makeMtxFromForwardAndUp.
// Omitting it shortens the branch from a failed acquisition to the accessor cleanup.
void PriestBossFastWarpMove::warpActorTo(s32 index, const sead::Vector3f& start,
                                         const sead::Vector3f& end, f32 frame) {
    constexpr s32 first_after_image = 19;
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!acquireEntryActor(first_after_image + index, &accessor))
        return;

    sead::Matrix34f mtx;
    sead::Vector3f forward;
    forward.setSub(index == 0 ? *mAfterImage0Pos_d : *mTargetPos_d, end);
    forward.y = 0.0f;
    forward.normalize();
    const auto up = sead::Vector3f::ey;
    ksys::util::makeMtxFromForwardAndUp(&mtx, forward, up, start);

    // Place the image at the start now. Its next message moves it towards the end.
    auto& image = mAfterImages[index];
    image.payload.mOwnerActor = mActor;
    image.payload.mPos = end;
    image.payload.mFrame = frame;
    image.payload.mIsFlagSet = index != 4;
    image.payload.mIsShieldRepair = false;
    image.payload.mIsElecSword = false;
    image.payload.mIsElecShield = false;
    image.pending = true;
    image.recipient = *accessor.getMessageTransceiverId();
    accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
    mPreparedMask |= 1u << index;
}

bool PriestBossFastWarpMove::init_(sead::Heap* heap) {
    return PriestBossCloneFastWarp::init_(heap);
}

void PriestBossFastWarpMove::enter_(ksys::act::ai::InlineParamPack* params) {
    PriestBossCloneFastWarp::enter_(params);
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    using ksys::phys::ContactLayer;
    cc->disableContactLayer(ContactLayer::EntityNPC);
    cc->disableContactLayer(ContactLayer::EntityNPC_NoHitPlayer);
    cc->disableContactLayer(ContactLayer::EntityObject);
    cc->disableContactLayer(ContactLayer::EntityGroundObject);
    cc->clearImpulseAccumulationDisabled(false);
    cc->clearIgnoreImpulses(false);

    // Entry samples both directions, but the turn uses the live target during the move.
    const auto transform = mActor->getMtx();
    auto front = transform.getBase(2);
    front.y = 0.0f;
    front.normalize();
    const auto pos = transform.getTranslation();
    const auto up = sead::Vector3f::ey;
    auto dir = *mMoveDstPos_d;
    dir -= pos;
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    act::getActorRotationMatrix(&mRotationMtx, mActor);
    mFrameTimer.reset(*mCurrentFrame_d, 1.0f);
    mAfterImage0Timer.reset(*mAfterImage0AppearFrame_s);
    mAfterImage1Timer.reset(*mAfterImage1AppearFrame_s);
    mPreparedMask = 0;
    act::addTgtRigidBodiesToWorld(mActor);
    if (*mCurrentFrame_d < *mAfterImage0AppearFrame_s) {
        if (*mIsCloseMove_d)
            warpActorTo(0, pos, pos, 0.0f);
        else
            warpActorTo(5, pos, pos, 0.0f);
    }

    mStartPos = pos;
    mFramesUntilHidden = 2;
}

void PriestBossFastWarpMove::calc_() {
    PriestBossCloneFastWarp::calc_();

    // Dispatch only images prepared before this tick, even if the controller is gone.
    for (auto& image : mAfterImages) {
        if (!image.pending)
            continue;
        mActor->sendMessageMaybe(image.recipient, ksys::MessageType{0x0800004d}, &image.payload,
                                 true);
        image.pending = false;
    }

    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    if (mFramesUntilHidden > 0) {
        if (--mFramesUntilHidden == 0) {
            mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
            act::removeTgtRigidBodiesFromWorld(mActor);
        }
        return;
    }

    act::getActorRotationMatrix(&mRotationMtx, mActor);
    const auto pos = mActor->getMtx().getTranslation();
    const auto up = sead::Vector3f::ey;
    auto dir = *ai::getEnemyTargetPos(mActor);
    dir -= *mMoveDstPos_d;
    ksys::util::projectOnPlane(&dir, dir, up);
    dir.normalize();
    act::rotateMatrixTowardsDir(&mRotationMtx, dir, up, true, 0.66f, 0.36f, 0.001f);

    // The move direction is evaluated, but only the appearance frame ends the warp.
    auto move_dir = *mMoveDstPos_d;
    move_dir -= pos;
    move_dir.normalize();
    mFrameTimer.update();
    if (mFrameTimer.value >= *mAppearFrame_s) {
        setFinished();
    } else {
        const auto dst = *mMoveDstPos_d;
        cc->setMtxForMove(sead::Matrix34f(mRotationMtx, dst));
    }

    // Each window observes the live timer, even after a preceding warpActorTo call.
    const auto& elapsed = mFrameTimer.value;
    const auto should_prepare = [this, &elapsed](s32 index, f32 start, f32 appear) {
        return start < appear && !(mPreparedMask & (1u << index)) && elapsed >= appear - 5.0f;
    };

    // Only the first segment counts from the running timer. Later segments use the
    // frame supplied by the caller, including when multiple segments start at once.
    if (should_prepare(2, *mCurrentFrame_d, *mAfterImage0AppearFrame_s))
        warpActorTo(2, mStartPos, *mAfterImage0Pos_d, *mAfterImage0AppearFrame_s - elapsed);
    if (should_prepare(3, *mCurrentFrame_d, *mAfterImage1AppearFrame_s))
        warpActorTo(3, *mAfterImage0Pos_d, *mAfterImage1Pos_d,
                    *mAfterImage1AppearFrame_s - *mCurrentFrame_d);
    if (should_prepare(4, *mCurrentFrame_d, *mAppearFrame_s))
        warpActorTo(4, *mAfterImage1Pos_d, *mMoveDstPos_d, *mAppearFrame_s - *mCurrentFrame_d);
}

void PriestBossFastWarpMove::leave_() {
    PriestBossCloneFastWarp::leave_();
    if (auto* cc = mActor->getCharacterController()) {
        cc->setContactNone();
        cc->clearImpulseAccumulationDisabled(true);
        cc->clearIgnoreImpulses(true);
    }
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
}

void PriestBossFastWarpMove::loadParams_() {
    PriestBossCloneFastWarp::loadParams_();
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mIsCloseMove_d, "IsCloseMove");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

}  // namespace uking::action
