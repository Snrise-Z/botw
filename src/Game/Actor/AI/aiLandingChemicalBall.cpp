#include "Game/Actor/AI/aiLandingChemicalBall.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"

namespace uking::ai {

LandingChemicalBall::LandingChemicalBall(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LandingChemicalBall::~LandingChemicalBall() {
    if (mBulletActor) {
        mBulletActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        mBulletActor = nullptr;
    }
}

// NON_MATCHING: pure codegen difference. The compiler normalises the result of the helper call
// through a shared return-true block and lays that block out before the call; our build
// tail-calls the helper and lays the call block out of line. The logic is identical.
bool LandingChemicalBall::init_(sead::Heap* heap) {
    if (uking::ai::isActorSpawnBlocked())
        return true;
    if (mExpandActorName_s.isEmpty())
        return true;
    return uking::ai::createAttackBulletActor(this);
}

void LandingChemicalBall::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* object = mActor->getChemicalObject(0))
        object->setElementEnabled(true);

    changeChild("着弾前", nullptr);
}

void LandingChemicalBall::leave_() {
    ksys::act::ai::Ai::leave_();
}

void LandingChemicalBall::calc_() {
    if (isCurrentChild("着弾前") && hasLanded()) {
        if (mBulletActor) {
            const sead::Vector3f scale(*mScale_s, *mScale_s, *mScale_s);
            mBulletActor->setProperties(0, mActor->getMtx(), nullptr, nullptr, &scale, false, 0,
                                        -1);
            mBulletActor = nullptr;
        }

        mActor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

// NON_MATCHING: pure codegen difference. The end iterator is built into a temporary and passed
// to the comparison in our build, while the original inlines its construction and only compares
// the begin iterator's index against its point count. The logic is identical.
bool LandingChemicalBall::hasLanded() {
    if (uking::act::isBgGroundHit(mActor, false))
        return true;
    if (uking::act::hasSteepContact(mActor, false))
        return true;
    if (mActor->getInWater().load())
        return true;

    if (!*mCheckColConInfo_s)
        return false;

    auto* body = mActor->getMainBody();
    if (!body)
        return false;

    if (auto* collision_info = body->getCollisionInfo();
        collision_info && !collision_info->getCollidingBodies().isEmpty())
        return true;

    if (auto* contact_info = body->getContactPointInfo();
        contact_info && contact_info->getNumContactPoints() != 0 &&
        contact_info->begin() != contact_info->end())
        return true;

    return false;
}

void LandingChemicalBall::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAttackIntensity_s, "AttackIntensity");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mCutGrassType_s, "CutGrassType");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mIsUseAtCollision_s, "IsUseAtCollision");
    getStaticParam(&mCheckColConInfo_s, "CheckColConInfo");
    getStaticParam(&mExpandActorName_s, "ExpandActorName");
}

}  // namespace uking::ai
