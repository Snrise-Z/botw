#include "Game/Actor/Camera/Action/actionCameraEventMove.h"

#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

// NON_MATCHING: constructing the polar vectors keeps the first normalized angle in a register
// until the second is ready. The front axis and sign stores are also paired differently.
CameraEventMove::CameraEventMove(const InitArg& arg)
    : CameraEvent(arg), mTargetMtx(sead::Matrix34f::ident), mOtherMtx(sead::Matrix34f::ident),
      mLookAtPos(sead::Vector3f::zero), mFrontMtx(sead::Matrix34f::ident),
      mInitialPolar(0.0f, act::normalizeAngleDeg(0.0f), act::normalizeAngleDeg(0.0f)),
      mAvoidancePolar(0.0f, act::normalizeAngleDeg(0.0f), act::normalizeAngleDeg(0.0f)) {}

CameraEventMove::~CameraEventMove() = default;

// NON_MATCHING: the radius is stored one operation earlier and the initial and goal angles use
// opposite temporary registers for the two subtractions.
void CameraEventMove::applyInterpolatedCameraState() {
    auto* camera = act::getCamera(this);
    if (!camera)
        return;

    sead::Vector3f goal;
    act::initPolarCoordFromVector(&goal, mTargetState.mPos - mTargetState.mAt);
    auto polar = mInitialPolar;
    polar.x += (goal.x - mInitialPolar.x) * mTimer.mValue;
    const f32 lat = act::normalizeAngleDeg(goal.y - mInitialPolar.y);
    polar.y = act::normalizeAngleDeg(act::normalizeAngleDeg(lat * mTimer.mValue) + polar.y);
    const f32 lng = act::normalizeAngleDeg(goal.z - mInitialPolar.z);
    polar.z = act::normalizeAngleDeg(act::normalizeAngleDeg(lng * mTimer.mValue) + polar.z);

    auto& state = camera->getControlBlock().getState();
    state.mAt = mInitialState.mAt + (mTargetState.mAt - mInitialState.mAt) * mTimer.mValue;
    state.mPos = state.mAt + act::calcVectorFromPolarCoord(polar);
    state.mFovy = mInitialState.mFovy + (mTargetState.mFovy - mInitialState.mFovy) * mTimer.mValue;
}

// NON_MATCHING: the temporary message type is stored four bytes lower in the stack frame.
void CameraEventMove::leaveEventImpl_() {
    if (*mCancelDrawOther_d) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mOtherLink, &accessor);
        sendMessageMaybe(*accessor.getMessageTransceiverId(), 0x3000002, nullptr);
    }
}

}  // namespace uking::action
