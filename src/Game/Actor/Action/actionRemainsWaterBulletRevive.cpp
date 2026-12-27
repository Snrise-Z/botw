#include "Game/Actor/Action/actionRemainsWaterBulletRevive.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

RemainsWaterBulletRevive::RemainsWaterBulletRevive(const InitArg& arg)
    : RemainsWaterBulletWait(arg) {}

RemainsWaterBulletRevive::~RemainsWaterBulletRevive() = default;

bool RemainsWaterBulletRevive::init_(sead::Heap* heap) {
    return RemainsWaterBulletWait::init_(heap);
}

void RemainsWaterBulletRevive::enter_(ksys::act::ai::InlineParamPack* params) {
    RemainsWaterBulletWait::enter_(params);

    auto* actor = mActor;
    act::disableActorPhysicsAndTargeting(actor, nullptr, false, false);
    if (auto* body = actor->getMainBody())
        body->setContactAll();

    ksys::xlink::xlinkSearchAndEmit(mActor, mXLinkKey_s.cstr(), ksys::xlink::SearchType::Both,
                                    &mReviveEffect);
    if (mReviveEffect.isValid()) {
        sead::Matrix34f mtx;
        makeMtxFacingTargetPos(&mtx);
        mReviveEffect.setMtx(mtx);
    }
}

void RemainsWaterBulletRevive::leave_() {
    RemainsWaterBulletWait::leave_();

    auto* actor = mActor;
    act::restoreActorPhysicsAndTargeting(actor, nullptr, false);
    if (auto* body = actor->getMainBody())
        body->setContactNone();
}

// NON_MATCHING: The final addition in the fallback direction's squared length has its two
// operands swapped. The grouping and the positive-length test are unchanged.
void RemainsWaterBulletRevive::makeMtxFacingTargetPos(sead::Matrix34f* mtx) const {
    sead::Vector3f dir;
    const auto pos = mActor->getMtx().getTranslation();
    dir = *mTargetPos_d - pos;
    dir.normalize();
    if (dir == sead::Vector3f{0.0f, 0.0f, 0.0f} || ksys::util::isVectorInvalid(dir)) {
        mActor->getMtx().getBase(dir, 2);
        dir.normalize();
    }
    ksys::util::makeDirMtx(*mtx, dir, sead::Vector3f::ey, pos, false);
}

bool RemainsWaterBulletRevive::isFinished() const {
    return RemainsWaterBulletWait::isFinished() || !mReviveEffect.isValid();
}

void RemainsWaterBulletRevive::loadParams_() {
    RemainsWaterBulletWait::loadParams_();
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void RemainsWaterBulletRevive::calc_() {
    RemainsWaterBulletWait::calc_();
}

}  // namespace uking::action
