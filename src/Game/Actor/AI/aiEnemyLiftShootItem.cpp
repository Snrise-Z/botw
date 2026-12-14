#include "Game/Actor/AI/aiEnemyLiftShootItem.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

EnemyLiftShootItem::EnemyLiftShootItem(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyLiftShootItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyLiftShootItem::enter_(ksys::act::ai::InlineParamPack* params) {
    changeToLiftChild();
}

void EnemyLiftShootItem::leave_() {
    if (mActor->getConnectedCalcChild())
        mActor->resetConnectedCalcChild(false);
}

void EnemyLiftShootItem::changeToLiftChild() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mShootItem_d, &accessor);

    // 0x08000001: sent to the item to notify it that it is being grabbed.
    sendMessageMaybe(*accessor.getMessageTransceiverId(), 0x08000001, mActor);

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(*mShootItem_d, "TargetActor", -1);
    pack.addVec3(getShootItemPos(), "TargetPos", -1);
    changeChild("持ち上げ", &pack);
}

sead::Vector3f EnemyLiftShootItem::getShootItemPos() const {
    sead::Vector3f pos = mActor->getMtx() * sead::Vector3f::ez;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(mShootItem_d, &accessor))
        pos = *ksys::act::acc::getPosition2(accessor);

    return pos;
}

// NON_MATCHING: the compiler assigns the inline param pack and the small position temporaries to
// different stack slots and keeps the translated position in different registers than the
// original, and it folds away a redundant null check of getConnectedCalcChild(). The logic is
// identical.
void EnemyLiftShootItem::calc_() {
    if (isCurrentChild("持ち上げ"))
        clearBoneControlLookAt(mActor);
    else {
        const sead::Vector3f target_pos = *mTargetPos_d;
        setBoneControlLookAtPosWithOffset(mActor, target_pos);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("移動") || isCurrentChild("回転")) {
            if (child->isFailed()) {
                // The child could not reach the target, so throw from just in front of the actor.
                const sead::Vector3f pos =
                    mActor->getMtx().getTranslation() + mActor->getMtx().getBase(2) * 3.0f;
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(pos, "TargetPos", -1);
                changeChild("投げつけ", &pack);
            } else {
                selectLiftedItemActionChild();
            }
        } else if (isCurrentChild("持ち上げ")) {
            if (child->isFinished())
                selectLiftedItemActionChild();
            else
                setFailed();
        } else {
            setFinished();
        }
    } else if (child->isChangeable() && isCurrentChild("移動")) {
        if (!mActor->getConnectedCalcChild() || !mActor->getConnectedCalcChild()->isCalc())
            setFailed();
        child->setDynamicParam(*mTargetPos_d, "TargetPos");
    }

    if (isCurrentChild("投げつけ"))
        child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the compiler schedules the target and actor position loads in a different order,
// keeps the direction vector and distance in different registers, and emits the range and angle
// comparisons as the equivalent opposite-branch forms. The logic is identical.
void EnemyLiftShootItem::selectLiftedItemActionChild() {
    const f32 dist = sead::Mathf::sqrt(
        ksys::util::sqXZDistance(*mTargetPos_d, mActor->getMtx().getTranslation()));

    sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();
    dir.y = 0.0f;
    dir.normalize();

    if (dir.dot(mActor->getMtx().getBase(2)) < sead::Mathf::cos(*mShootAngle_s) ||
        dist > *mShootDist_s) {
        if (dist > *mShootDist_s) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("移動", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("回転", &pack);
        }
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("投げつけ", &pack);
    }
}

void EnemyLiftShootItem::loadParams_() {
    getStaticParam(&mShootAngle_s, "ShootAngle");
    getStaticParam(&mShootDist_s, "ShootDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mShootItem_d, "ShootItem");
}

}  // namespace uking::ai
