#include "Game/Actor/AI/aiEnemyFindShootable.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Attention/actAttCheckArg.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyFindShootable::EnemyFindShootable(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool EnemyFindShootable::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the local accessor is allocated at a different point in the stack frame, which
// shifts the stack temporaries used for the inline parameter pack; the instructions and the
// logic are otherwise identical.
void EnemyFindShootable::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(mTargetActor_d, &access);

    const sead::Matrix34f& mtx = access.getActorMtx();
    mTargetPos.x = mtx.m[0][3];
    mTargetPos.y = mtx.m[1][3];
    mTargetPos.z = mtx.m[2][3];
    mTargetHasCalcParent = access.checkFlag2(0x1e);

    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("接近", &pack);
}

void EnemyFindShootable::leave_() {
    if (getActor()->getConnectedCalcChild())
        getActor()->resetConnectedCalcChild(false);
    clearBoneControlLookAt(getActor());
}

// NON_MATCHING: the compiler keeps the parameter addresses in different preserved slots, so
// one more value is spilled and the string temporary is placed elsewhere; the calls are identical.
void EnemyFindShootable::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getStaticParam(&mAttOffset_s, "AttOffset");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
    getStaticParam(&mGrabCheckRadius_s, "GrabCheckRadius");
    getStaticParam(&mChaseItemDist_s, "ChaseItemDist");
    getStaticParam(&mChaseItemSpeed_s, "ChaseItemSpeed");
}

void EnemyFindShootable::changeToActionChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addActor(*mTargetActor_d, "ShootItem", -1);
    pack.addVec3(*getEnemyTargetPos(getActor()), "TargetPos", -1);
    changeChild("アクション", &pack);
}

bool EnemyFindShootable::checkGrab() {
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(mTargetActor_d, &access);

    ksys::act::AttCheckArg arg;
    arg.mtx = getActor()->getMtx();

    const sead::Vector3f& scale = getActor()->getScale();
    sead::Vector3f offset;
    offset.x = mAttOffset_s->x * scale.x;
    offset.y = mAttOffset_s->y * scale.y;
    offset.z = mAttOffset_s->z * scale.z;
    arg.mtx.setTranslation(arg.mtx * offset);
    arg.radius = *mGrabCheckRadius_s;
    arg.canGrabHeavy = *mCanGrabHeavy_s;
    arg.isGrab = true;
    arg.isForced = false;

    return access.checkAttClient("Grab", getActor(), arg, false);
}

// NON_MATCHING: the attention check argument is allocated at a different point in the stack frame,
// and the offset transform is scheduled differently with the operands of the commutative
// multiplications swapped; the control flow, calls and results are identical.
void EnemyFindShootable::calc_() {
    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(mTargetActor_d, &access);

    const sead::Matrix34f& mtx = access.getActorMtx();
    mTargetPos.x = mtx.m[0][3];
    mTargetPos.y = mtx.m[1][3];
    mTargetPos.z = mtx.m[2][3];
    mTargetHasCalcParent = access.checkFlag2(0x1e);

    if (isCurrentChild("接近")) {
        const sead::Vector3f pos = mTargetPos;
        setBoneControlLookAtPosWithOffset(getActor(), pos);
    } else {
        clearBoneControlLookAt(getActor());
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("接近")) {
            if (checkGrab())
                changeToActionChild();
            else
                setFailed();
        } else {
            setFinished();
            return;
        }
    } else if (child->isChangeable() && isCurrentChild("接近")) {
        if (!mTargetActor_d->hasProc() || mTargetHasCalcParent ||
            isCatchTargetUncatchable(mTargetActor_d, *mChaseItemDist_s, *mChaseItemSpeed_s,
                                     sead::Mathf::pi() / 2, getActor())) {
            setFailed();
            return;
        }
        if (checkGrab())
            changeToActionChild();
    }

    auto* current = getCurrentChild();
    if (isCurrentChild("接近"))
        current->setDynamicParam(mTargetPos, "TargetPos");
    else
        current->setDynamicParam(*getEnemyTargetPos(getActor()), "TargetPos");
}

}  // namespace uking::ai
