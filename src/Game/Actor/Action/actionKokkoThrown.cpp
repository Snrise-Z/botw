#include "Game/Actor/Action/actionKokkoThrown.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

KokkoThrown::KokkoThrown(const InitArg& arg) : Thrown(arg) {}

KokkoThrown::~KokkoThrown() = default;

bool KokkoThrown::init_(sead::Heap* heap) {
    return Thrown::init_(heap);
}

void KokkoThrown::enter_(ksys::act::ai::InlineParamPack* params) {
    Thrown::enter_(params);

    mSavedGravityScale = 1.0f;
    mPrevIsThrowUpdateDone = false;

    if (!mIsSkipThrowUpdate) {
        auto* actor = mActor;
        if (actor && !mIsThrowUpdateDone) {
            if (auto* cc = actor->getCharacterController())
                mSavedGravityScale = cc->mGravityFactor;
            else if (auto* body = actor->getMainBody())
                mSavedGravityScale = body->getGravityFactor();
        }
    }

    *mIsChangeableStateFreeFall_a = false;
}

void KokkoThrown::leave_() {
    Thrown::leave_();

    if (auto* actor = mActor) {
        if (auto* cc = actor->getCharacterController())
            cc->setGravityFactor(mSavedGravityScale);
        else if (auto* body = actor->getMainBody())
            body->setGravityFactor(mSavedGravityScale);
    }

    *mIsChangeableStateFreeFall_a = true;
}

void KokkoThrown::loadParams_() {
    Thrown::loadParams_();
    getStaticParam(&mGravityScale_s, "GravityScale");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
}

void KokkoThrown::calc_() {
    Thrown::calc_();

    if (!mPrevIsThrowUpdateDone) {
        auto* actor = mActor;
        if (actor && mIsThrowUpdateDone) {
            if (auto* cc = actor->getCharacterController())
                cc->setGravityFactor(*mGravityScale_s);
            else if (auto* body = actor->getMainBody())
                body->setGravityFactor(*mGravityScale_s);
        }
    }

    mPrevIsThrowUpdateDone = mIsThrowUpdateDone;
}

}  // namespace uking::action
