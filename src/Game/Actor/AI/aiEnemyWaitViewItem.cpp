#include "Game/Actor/AI/aiEnemyWaitViewItem.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyWaitViewItem::EnemyWaitViewItem(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyWaitViewItem::~EnemyWaitViewItem() = default;

bool EnemyWaitViewItem::isFailed() const {
    if (ksys::act::ai::ActionBase::isFailed())
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyWaitViewItem::isFinished() const {
    return ksys::act::ai::ActionBase::isFinished();
}

bool EnemyWaitViewItem::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyWaitViewItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyWaitViewItem::enter_(ksys::act::ai::InlineParamPack* params) {
    selectReactionChild(true);
}

void EnemyWaitViewItem::selectReactionChild(bool force) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);

    if (uking::act::isEnemyShownNoise(accessor)) {
        if (force || !isCurrentChild("囃し立てる"))
            changeToJeer();
    } else if (uking::act::isEnemyShownHappy(accessor)) {
        if (force || !isCurrentChild("団欒"))
            changeToGathering();
    } else if (uking::act::isEnemyShownSit(accessor)) {
        if (force || !isCurrentChild("しょんぼり"))
            changeToDejected();
    } else {
        if (force || !isCurrentChild("注視"))
            changeToGaze();
    }
}

bool EnemyWaitViewItem::isTargetActorShownHappy() const {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    return uking::act::isEnemyShownHappy(accessor);
}

void EnemyWaitViewItem::calc_() {
    if (!mTargetActor_d->hasProc())
        setFailed();

    auto* child = getCurrentChild();
    if (child->isChangeable())
        selectReactionChild(false);

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);
    child->setDynamicParam(target_pos, "TargetPos");
}

void EnemyWaitViewItem::changeToGathering() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("団欒", &params);
}

void EnemyWaitViewItem::changeToDejected() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("しょんぼり", &params);
}

void EnemyWaitViewItem::changeToGaze() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("注視", &params);
}

void EnemyWaitViewItem::changeToJeer() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(mTargetActor_d, &accessor);
    sead::Vector3f target_pos;
    accessor.getActorMtx().getTranslation(target_pos);

    ksys::act::ai::InlineParamPack params;
    params.addVec3(target_pos, "TargetPos", -1);
    changeChild("囃し立てる", &params);
}

void EnemyWaitViewItem::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyWaitViewItem::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
