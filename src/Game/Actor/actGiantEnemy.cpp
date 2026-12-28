#include "Game/Actor/actGiantEnemy.h"

#include <heap/seadHeap.h>
#include <new>

#include "Game/Actor/actGiantArmor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::act {

GiantEnemy::GiantEnemy(const CreateArg& arg) : Enemy(arg), mArmorLinks{this}, mUnitList{this} {}

// NON_MATCHING: the non-virtual destructor thunks recompute the address of the last armour link
// instead of keeping it live as the original does; the destruction sequence is identical.
GiantEnemy::~GiantEnemy() = default;

GiantEnemy* GiantEnemy::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) GiantEnemy(arg);
}

void GiantEnemy::deleteAndCreateDropAndEmit(s32 delete_reason) {
    Enemy::deleteAndCreateDropAndEmit(delete_reason);
    incrementGiantOrSandwormDefeatCount();
}

// NON_MATCHING: the necklace tag constant is materialised with a different mov/movk split.
void GiantEnemy::setNecklaceFlag(s32 flag) {
    if (flag < 2)
        return;

    if (ksys::act::hasTag(this, 0x78adc2cb))
        Enemy::setNecklaceFlag(flag);
}

bool GiantEnemy::prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) {
    if (!Enemy::prepareInit_(heap, arg))
        return false;

    if (getName().findIndex("Golem") == -1)
        mIk = createGiantEnemyIk(heap, this);
    else
        mIk = createGolemIk(heap, this);

    return true;
}

void GiantEnemy::preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) {
    if (mIk) {
        delete mIk;
        mIk = nullptr;
    }

    Enemy::preDelete2_(arg);
}

void GiantEnemy::enterCalcSetup() {
    if (mIk)
        mIk->reset();

    Enemy::enterCalcSetup();
}

void GiantEnemy::onEnterCalcInit() {
    Enemy::onEnterCalcInit();

    if (!mDamageCallback.mDamageManager)
        getDamageMgr()->addDamageCallback(0, &mDamageCallback);
}

bool GiantEnemy::startPreparingForPreDelete_() {
    if (!Enemy::startPreparingForPreDelete_())
        return false;

    if (auto* mgr = getDamageMgr())
        mgr->removeDamageCallback(&mDamageCallback);

    return true;
}

void GiantEnemy::preCalc() {
    Enemy::preCalc();
}

void GiantEnemy::beforeModelMatrixUpdate() {}

bool GiantEnemy::calcBoneControl() {
    const bool result = Enemy::calcBoneControl();

    if (!mIkSuspended && mIk)
        mIk->calc();

    return result;
}

void GiantEnemy::preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) {
    updateLinkedGiantArmors(&mArmorLinks, this);
    Enemy::preCalcBegin(setter);
}

void GiantEnemy::postCalcEnd() {
    mUnitList.update();
}

void GiantEnemy::onSleepRequested_(ksys::act::BaseProc::SleepWakeReason reason) {
    DynamicActor::onSleepRequested_(reason);
    sleepGiantArmors(&mArmorLinks, reason);
}

void GiantEnemy::onWakeUpRequested_(ksys::act::BaseProc::SleepWakeReason reason) {
    Actor::preWakeUp(reason);
    wakeUpGiantArmors(&mArmorLinks, reason);
}

void GiantEnemy::onDeleteRequested_(ksys::act::BaseProc::DeleteReason reason) {
    Enemy::onDeleteRequested_(reason);
    deleteGiantArmors(&mArmorLinks);
}

void GiantEnemy::forwardEventJoinRequest(void* request) {
    Enemy::forwardEventJoinRequest(request);
    forwardEventJoinRequestToGiantArmors(&mArmorLinks, request);
}

void GiantEnemy::getBodyCenterPos(sead::Vector3f* out) {
    if (mBody && mBody->isAddedToWorld()) {
        mBody->getCenterOfMassInWorld(out);
        return;
    }

    Actor::getWorldPos(out);
}

void GiantEnemy::getCameraAlphaHideShallow(f32* alpha, s32* type) {
    if (ksys::act::hasTag(this, 0xa4c7ba34)) {
        *alpha = 0.4f;
        *type = 0;
        return;
    }

    Actor::getCameraAlphaHideShallow(alpha, type);
}

void GiantEnemy::getCameraAlphaHideShallowInstant(f32* alpha, s32* type) {
    if (ksys::act::hasTag(this, 0xa4c7ba34)) {
        *alpha = 0.4f;
        *type = 2;
        return;
    }

    Actor::getCameraAlphaHideShallowInstant(alpha, type);
}

void GiantEnemy::getCameraAlphaHideDeep(f32* alpha, s32* type) {
    if (ksys::act::hasTag(this, 0xa4c7ba34)) {
        *alpha = 0.4f;
        *type = 0;
        return;
    }

    Actor::getCameraAlphaHideDeep(alpha, type);
}

void GiantEnemy::getCameraAlphaHideDeepInstant(f32* alpha, s32* type) {
    if (ksys::act::hasTag(this, 0xa4c7ba34)) {
        *alpha = 0.4f;
        *type = 2;
        return;
    }

    Actor::getCameraAlphaHideDeepInstant(alpha, type);
}

void* GiantEnemy::getIkController() {
    if (!mIk)
        return nullptr;

    return mIk->getIkController();
}

}  // namespace uking::act
