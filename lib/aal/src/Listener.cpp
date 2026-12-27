#include "aal/Listener.h"

#include "aal/ListenerPoser.h"

namespace aal {

// NON_MATCHING: The two zero channel gains are stored after constructing the independent
// directivity object. SEAD also clears both list links; the sole caller,
// ListenerMgr::createListener, clears them again before insertion without reading them.
Listener::Listener()
    : mVolume(1.0f), mIgnoreDepth(false), mPlanarDistanceScale(1.0f), mUseCameraForAngle(false),
      mPoser(nullptr), mViewMatrix(sead::Matrix34f::ident), mMatrix(sead::Matrix34f::ident),
      mCameraMatrix(sead::Matrix34f::ident), mCameraPosition(sead::Vector3f::zero),
      mVelocity(sead::Vector3f::zero), mResetVelocity(true), mVelocityMode(0) {
    mChannelVolume[1] = 0.0f;
    mChannelVolume[2] = 0.0f;
    setObjName("Listener");
    mChannelVolume[0] = -1.0f;
}

Listener::~Listener() = default;

// NON_MATCHING: Register allocation differs in the camera eye calculation and the three
// independent velocity differences are scheduled in a different order.
void Listener::calc() {
    sead::Vector3f previous;
    mMatrix.getTranslation(previous);
    if (mPoser)
        mPoser->updateListenerMatrix(&mViewMatrix, &mCameraMatrix);
    else
        mCameraMatrix = mViewMatrix;

    // For a camera view [R | t], the eye is at -transpose(R) * t.
    const auto& view = mCameraMatrix.m;
    for (s32 axis = 0; axis < 3; ++axis) {
        mCameraPosition.e[axis] =
            -view[0][axis] * view[0][3] - view[1][axis] * view[1][3] - view[2][axis] * view[2][3];
    }
    mMatrix.setInverse(mViewMatrix);

    if (mVelocityMode == 0) {
        if (mResetVelocity) {
            mVelocity = sead::Vector3f::zero;
            mResetVelocity = false;
        } else {
            mVelocity = mMatrix.getTranslation() - previous;
        }
    }

    if (mDirectivity.mInitialized) {
        sead::Matrix34f coneMatrix = mMatrix;
        coneMatrix.setBase(2, -mMatrix.getBase(2));
        mDirectivity.mCone.setActorMatrix(coneMatrix);
    }
}

void Listener::setPoser(ListenerPoser* poser) {
    mPoser = poser;
}

void Listener::calcLocalPosition(sead::Vector3f* out, const sead::Vector3f& pos) const {
    out->setMul(mViewMatrix, pos);
    if (mIgnoreDepth)
        out->z = 0.0f;
}

f32 Listener::calcLocalDistance(const sead::Vector3f& pos) const {
    if (mIgnoreDepth) {
        sead::Vector3f local;
        calcLocalPosition(&local, pos);
        return local.length();
    }
    return (pos - mMatrix.getTranslation()).length();
}

void Listener::calcLocalPositionForAngle(sead::Vector3f* out, const sead::Vector3f& pos) const {
    sead::Matrix34f view;
    if (mUseCameraForAngle)
        view = mCameraMatrix;
    else
        view = mViewMatrix;
    out->setMul(view, pos);
    if (mIgnoreDepth)
        out->z = 0.0f;
}

// NON_MATCHING: The compiler prepares the translation lanes earlier and allocates different
// registers. Both input matrices are read before writing the product, including for in-place
// transforms.
void Listener::calcLocalMatrixForAngle(sead::Matrix34f* out, const sead::Matrix34f& matrix) const {
    sead::Matrix34f view;
    if (mUseCameraForAngle)
        view = mCameraMatrix;
    else
        view = mViewMatrix;
    out->setMul(view, matrix);
    if (mIgnoreDepth)
        out->m[2][3] = 0.0f;
}

void Listener::setObjName(const sead::SafeStringBase<char>& name) {
    FixedNamedObj<32>::setObjName(name);
}

}  // namespace aal
