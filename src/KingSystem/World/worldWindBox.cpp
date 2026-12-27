#include "KingSystem/World/worldWindBox.h"

#include "KingSystem/Physics/RigidBody/physRigidBodyBox.h"
#include "KingSystem/World/worldElementWindBox.h"

namespace ksys::world {

WindBox::WindBox()
    : mElement(nullptr), mRigidBody(nullptr), mWindSpeed(20.0f), mDirection(1.0f, 0.0f, 0.0f),
      mElementType(0), mDisableInDemo(false), mInitialized(false) {}

bool WindBox::updateForPreDelete() {
    return !mRigidBody || !mRigidBody->isAddedToWorld();
}

void WindBox::setTransform(const sead::Matrix34f& matrix) {
    if (!mRigidBody)
        return;
    if (auto* box = sead::DynamicCast<phys::BoxRigidBody>(mRigidBody))
        box->setTransform(matrix);
}

void WindBox::setExtents(const sead::Vector3f& extents) {
    if (!mRigidBody)
        return;
    if (auto* box = sead::DynamicCast<phys::BoxRigidBody>(mRigidBody))
        box->setExtents(extents);
}

void WindBox::deactivate(bool reset_links) {
    if (!mInitialized)
        return;

    if (mElement) {
        delete mElement;
        mElement = nullptr;
    }

    if (!mRigidBody)
        return;
    if (reset_links)
        mRigidBody->removeFromWorldAndResetLinks();
    else if (mRigidBody->isAddedToWorld() || mRigidBody->isAddingBodyToWorld())
        mRigidBody->removeFromWorld();
}

}  // namespace ksys::world
