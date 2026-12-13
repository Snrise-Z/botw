#include "KingSystem/World/worldWindMgr.h"
#include <aal/Shape.h>
#include <cstring>
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/World/worldWind.h"
#include "KingSystem/World/worldWindCapsule.h"

namespace ksys::world {

WindCapsule::WindCapsule()
    : _8(nullptr), mRigidBody(nullptr), mFlags(0), _1c(1.0f), _50(1.0f), _54(1.0f),
      mEventELink(nullptr), mEventELinkCreateId(0), mEventSLink(nullptr), mEventSLinkCreateId(0),
      mShape(nullptr), _80(0) {}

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
    _2c = 15.0f;
    _30 = 0.0f;
    _34 = sead::Vector3f(1.0f, 0.0f, 0.0f);
    _40 = sead::Vector3f(1.0f, 0.0f, 0.0f);
    _4c = 15.0f;
    _50 = 0.0f;
    _54 = 0.0f;
    _58 = 0.0f;
    _5c = 0.0f;
    _60 = 0.0f;
    _64 = 0;
    _68 = 0.0f;
    _6c = 0.0f;
    mWindState._8 = false;
    mWindState._c = 0;
    mWindState._10 = 1.0f;
    memset(&mDefaultTexture, 0, sizeof(mDefaultTexture));
}

WindMgr::~WindMgr() = default;

nn::gfx::ResTextureData* WindMgr::getWindTexture() {
    if (mFlags & 0x40)
        return &mDefaultTexture;
    return &mWind->mResTextureData;
}

}  // namespace ksys::world
