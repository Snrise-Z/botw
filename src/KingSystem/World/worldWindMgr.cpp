#include "KingSystem/World/worldWindMgr.h"
#include <aal/Shape.h>
#include <cstring>
#include "KingSystem/Physics/RigidBody/physRigidBodyCapsule.h"
#include "KingSystem/World/worldWind.h"
#include "KingSystem/World/worldWindCapsule.h"

namespace ksys::world {

WindCapsule::WindCapsule()
    : mElement(nullptr), mRigidBody(nullptr), mFlags(0), mScale(1.0f), mLength(1.0f), mRadius(1.0f),
      mShape(nullptr), mIsAscending(false) {}

WindCapsule::~WindCapsule() {
    deinit(true);

    if (mRigidBody) {
        if (mRigidBody->isAddedToWorld())
            mRigidBody->removeFromWorldImmediately();
        delete mRigidBody;
        mRigidBody = nullptr;
    }

    if (mShape) {
        mShape->destroy();
        mShape = nullptr;
    }
}

// NON_MATCHING: the compiler groups the adjacent constant field initialisations into different
// pairs than the original does (the original merges the (0, 1.0f) pair at 0x3c/0x40 and the
// aligned all-zero blocks at 0x50 and 0x60 into wider stores, while this merges pairs shifted by
// four bytes), so a couple fewer stores are emitted; the fields and their values are identical.
WindMgr::WindMgr() {
    mWind = nullptr;
    mFlags = 0x18;
    mWindSpeed = 15.0f;
    mWindTime = 0.0f;
    mWindDirection = sead::Vector3f(1.0f, 0.0f, 0.0f);
    mManualWindDirection = sead::Vector3f(1.0f, 0.0f, 0.0f);
    mManualWindSpeed = 15.0f;
    mWindDirX = 0.0f;
    mWindDirZ = 0.0f;
    mPrevWindDirX = 0.0f;
    mPrevWindDirZ = 0.0f;
    mGustStrength = 0.0f;
    mGustTimer = 0.0f;
    mSmoothedGust = 0.0f;
    mGustAccumulated = 0.0f;
    mWindState.mShouldReroll = false;
    mWindState.mState = 0;
    mWindState.mTransition = 1.0f;
    memset(&mDefaultTexture, 0, sizeof(mDefaultTexture));
}

WindMgr::~WindMgr() = default;

nn::gfx::ResTextureData* WindMgr::getWindTexture() {
    if (mFlags & 0x40)
        return &mDefaultTexture;
    return &mWind->mResTextureData;
}

}  // namespace ksys::world
