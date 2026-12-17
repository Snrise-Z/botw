#include "Game/Actor/AI/aiPreyDead.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

PreyDead::PreyDead(const InitArg& arg) : ksys::act::ai::Ai(arg), mPreyDeadSender(*getActor()) {}

PreyDead::~PreyDead() = default;

bool PreyDead::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PreyDead::enter_(ksys::act::ai::InlineParamPack* params) {
    uking::act::disableAttClientsAndTgtBodyContact(mActor);

    if (auto* controller = mActor->getCharacterController())
        controller->getMtx().getTranslation(mCharacterPos);

    ksys::act::disableAllAttClients(mActor);

    if (auto* rideable = mActor->getRideable())
        rideable->mProcLink.mRideState = 0x200;

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Alive);

    mTimer.reset(-1.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addBool(false, "IsEnableThrowOffAttack", -1);
    changeChild("倒れ中", &pack);
}

void PreyDead::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeChild("停止");

    if (!*mIsEmitForceEscapeSignal_s || !isCurrentChild("倒れ中"))
        return;

    mTimer.update();
    if (mTimer.value <= sead::Mathf::epsilon()) {
        mTimer.reset(4.0f);

        sead::Vector3f pos;
        auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
        if (enemy) {
            ksys::act::ActorLinkConstDataAccess accessor;
            if (ksys::act::acquireActor(&enemy->mInterestTargetLink, &accessor)) {
                accessor.getActorMtx().getTranslation(pos);
            } else {
                mActor->getMtx().getTranslation(pos);

                // Move the position one unit toward the player. If the player is standing at
                // the exact same spot, move it one unit along the actor's third basis vector
                // instead.
                sead::Vector3f dir = uking::act::getPlayerPosition() - pos;
                if (dir.normalize() > 0.0f)
                    pos += dir;
                else
                    pos -= enemy->getMtx().getBase(2);
            }
        } else {
            // Upstream uses the cast result here as well even though it is null in this branch;
            // the compiler turns that into loads from the matrix member offsets.
            pos = mActor->getMtx().getTranslation() - enemy->getMtx().getBase(2);
        }

        uking::act::sendMessageToAwarePrey(mActor, *mSendRadius_s, &mPreyDeadSender, &pos, 3);
    }
}

void PreyDead::leave_() {
    if (auto* controller = mActor->getCharacterController())
        controller->setMtxTranslation(mCharacterPos);

    if (auto* rideable = mActor->getRideable())
        rideable->mProcLink.mRideState &= ~0x200u;
}

bool PreyDead::isChangeable() const {
    return isCurrentChild("停止");
}

void PreyDead::loadParams_() {
    getStaticParam(&mSendRadius_s, "SendRadius");
    getStaticParam(&mIsEmitForceEscapeSignal_s, "IsEmitForceEscapeSignal");
}

}  // namespace uking::ai
