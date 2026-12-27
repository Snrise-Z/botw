#include "Game/Actor/Action/actionTurnAndLookAtToObjectNow.h"

#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include "Game/Actor/NPC/actNpc.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

TurnAndLookAtToObjectNow::TurnAndLookAtToObjectNow(const InitArg& arg) : LookAtObject(arg) {}

TurnAndLookAtToObjectNow::~TurnAndLookAtToObjectNow() = default;

bool TurnAndLookAtToObjectNow::init_(sead::Heap* heap) {
    return LookAtObject::init_(heap);
}

// NON_MATCHING: the compiler copies the initial position with a wider load and emits separate
// calls for the named and linked lookups instead of sharing their argument setup and result test.
void TurnAndLookAtToObjectNow::enter_(ksys::act::ai::InlineParamPack*) {
    initLookAtParams();
    ksys::act::BaseProcLink link;
    auto pos = sead::Vector3f::zero;
    bool found = true;
    if (mObjectId == 0)
        found = findLookAtTarget(&link, &pos, mActorName, mUniqueName);
    else if (mObjectId == 4)
        found = findLinkedLookAtTarget(&link, &pos, mActorName);
    if (!found) {
        mSkipTurn = true;
        mFaceId = 0;
    }

    if (link.hasProc())
        calcLookAtTargetDir(&link, &sead::Vector3f::zero);
    else
        calcLookAtTargetDir(nullptr, &pos);

    if (auto* npc = sead::DynamicCast<act::NPC>(getActor())) {
        if (mFaceId == 0)
            npc->clearLookAt(mIsValid);
        else if (mFaceId == 1)
            npc->setLookAt(mIsValid, act::NPC::LookAtType::None, sead::Vector3f::zero, nullptr,
                           sead::Vector3f::zero);
    } else {
        setFailed();
    }
    startTurn();
}

void TurnAndLookAtToObjectNow::leave_() {
    if (auto* controller = getActor()->getCharacterController())
        controller->setAngularVelocity(sead::Vector3f::zero);
}

void TurnAndLookAtToObjectNow::loadParams_() {
    LookAtObject::loadParams_();
    getDynamicParam(&mIsConfront_d, "IsConfront");
}

void TurnAndLookAtToObjectNow::calc_() {
    LookAtObject::calc_();
    act::dampHorizontalLinearVelocity(getActor(), -sead::Vector3f::ey, 0.0f);
    auto* controller = getActor()->getCharacterController();
    if (isFinished() || isFailed())
        act::reduceAngularVelocityByRatio(getActor(), 0.0f);
    else if (controller)
        updateTurn(controller);
}

void TurnAndLookAtToObjectNow::startTurn() {
    auto* controller = getActor()->getCharacterController();
    if (mSkipTurn) {
        setFinished();
        return;
    }

    mTargetDir.y = 0.0f;
    mTargetDir.normalize();
    // The immediate turn still computes the current horizontal heading, but never eases from it.
    auto front = getActor()->getMtx().getBase(2);
    front.y = 0.0f;
    front.normalize();
    if (controller) {
        controller->setSpeed(0.0f);
        controller->setAngularVelocity(sead::Vector3f::zero);
    }
}

// NON_MATCHING: the compiler schedules the identity loads earlier and splits the zero stores
// for the scale matrix. The rotation, scale and translation products have the same order.
void TurnAndLookAtToObjectNow::updateTurn(ksys::phys::CharacterController*) {
    sead::Matrix34f mtx;
    mtx.makeIdentity();
    auto dir = mTargetDir;
    dir.y = 0.0f;
    dir.normalize();

    auto orientation = mtx;
    sead::Quatf q;
    if (q.makeVectorRotation(mtx.getBase(2), dir)) {
        sead::Matrix34f rotation;
        rotation.fromQuat(q);
        orientation.setMul(rotation, mtx);
    }
    mtx.makeS(getActor()->getScale());
    mtx.setMul(orientation, mtx);
    sead::Matrix34f translation;
    translation.makeT(getActor()->getMtx().getTranslation());
    mtx.setMul(translation, mtx);
    getActor()->setMtx(mtx, false, true);
    setFinished();
}

}  // namespace uking::action
