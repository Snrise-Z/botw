#include "Game/Actor/AI/aiFlyInsectRoam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>
#include <utility>
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

FlyInsectRoam::FlyInsectRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

FlyInsectRoam::~FlyInsectRoam() = default;

bool FlyInsectRoam::init_(sead::Heap* heap) {
    mTerritoryRadius =
        *mTerritoryRadius_s + *mTerritoryRadiusRand_s * sead::GlobalRandom::instance()->getF32();
    return true;
}

void FlyInsectRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    mTurnAwayFromContact = false;
    changeToWanderFly();
    mLandingCooldown.reset(30.0f);
}

static bool hasSurfaceContact(ksys::act::Actor* actor) {
    return act::hasSteepContact(actor, false) || act::isBgGroundHit(actor, false);
}

// NON_MATCHING: The negated gravity vector spills before normalization, and the height
// range endpoints are exchanged using integer registers rather than floating-point ones.
void FlyInsectRoam::changeToWanderFly() {
    sead::Vector3f dir;
    mActor->getMtx().getBase(dir, 2);
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    const f32 radius = mTerritoryRadius;
    if (mTurnAwayFromContact) {
        if (hasSurfaceContact(mActor)) {
            sead::Vector3f gravity;
            act::getActorGravity(&gravity, mActor);
            auto up = -gravity;
            if (up.normalize() < sead::Mathf::epsilon())
                up = sead::Vector3f::ey;

            const act::OnGroundContact* contact;
            if (act::getNumSteepContactsForActor(mActor) > 0) {
                contact = act::getSteepContact(mActor, 0);
            } else {
                act::getNumOnGroundContactsForActor(mActor);
                contact = act::getOnGroundContactForActor(mActor, 0);
            }
            ksys::util::projectOnPlane(&dir, contact->separatingNormal, up);
        } else {
            sead::rotateY(&dir, ksys::util::normalizeAngleRad(sead::Mathf::pi()));
        }
    } else {
        const auto delta = pos - *mTargetPos_d;
        const f32 dist = sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z);
        if (dist > radius) {
            dir = -delta;
        } else {
            f32 turn = 0.0f;
            if (dist > radius * 0.5f) {
                const f32 side = delta.cross(dir).y;
                const f32 angle = *mMaxRotRandOuter_s * sead::GlobalRandom::instance()->getF32() +
                                  sead::Mathf::deg2rad(10.0f);
                const f32 rotation = ksys::util::normalizeAngleRad(angle);
                turn += side > 0.0f ? rotation : -rotation;
            } else {
                const f32 limit = *mMaxRotRand_s;
                const f32 angle = sead::GlobalRandom::instance()->getF32Range(-limit, limit);
                turn += ksys::util::normalizeAngleRad(angle);
            }
            sead::rotateY(&dir, turn);
        }
    }

    dir.normalize();
    const f32 distance =
        *mRePathDist_s + *mRePathDistRand_s * sead::GlobalRandom::instance()->getF32();
    auto target = dir * distance + pos;
    auto offset = target - *mTargetPos_d;
    if (offset.normalize() > radius)
        target = (radius * 0.8f) * offset + *mTargetPos_d;

    f32 low = mTargetPos_d->y + *mMinHeight_s;
    f32 high = mTargetPos_d->y + *mMaxHeight_s;
    if (low > high)
        std::swap(low, high);
    low = sead::Mathf::max(low, pos.y - *mRePathYDistRand_s);
    high = sead::Mathf::min(high, pos.y + *mRePathYDistRand_s);
    // The two height ranges can be disjoint. In that case sample between the nearest ends.
    if (low == high)
        target.y = low;
    else if (low > high)
        target.y = sead::GlobalRandom::instance()->getF32Range(high, low);
    else
        target.y = sead::GlobalRandom::instance()->getF32Range(low, high);

    mTurnAwayFromContact = false;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("徘徊飛行", &pack);
}

void FlyInsectRoam::calc_() {
    mLandingCooldown.update();
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("着地"))
            mLandingCooldown.reset(30.0f);
        else if (child->isFailed())
            mTurnAwayFromContact = true;
        changeToWanderFly();
        return;
    }

    if (child->isChangeable() && *mIsEnableOnLand_s && isCurrentChild("徘徊飛行") &&
        mLandingCooldown.value <= sead::Mathf::epsilon() &&
        (hasSurfaceContact(mActor) || hasWoodContact())) {
        mTurnAwayFromContact = true;
        changeChild("着地");
    }
}

bool FlyInsectRoam::hasWoodContact() const {
    auto* controller = mActor->getCharacterController();
    if (!controller)
        return false;
    const auto* info = controller->getContactPointInfo();
    if (!info)
        return false;
    const auto end = info->end();
    for (auto it = info->begin(); it != end; ++it) {
        if ((*it)->material_mask_b.getMaterial() == ksys::phys::Material::Wood)
            return true;
    }
    return false;
}

void FlyInsectRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void FlyInsectRoam::loadParams_() {
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRand_s, "TerritoryRadiusRand");
    getStaticParam(&mMinHeight_s, "MinHeight");
    getStaticParam(&mMaxHeight_s, "MaxHeight");
    getStaticParam(&mRePathDist_s, "RePathDist");
    getStaticParam(&mRePathDistRand_s, "RePathDistRand");
    getStaticParam(&mRePathYDistRand_s, "RePathYDistRand");
    getStaticParam(&mMaxRotRand_s, "MaxRotRand");
    getStaticParam(&mMaxRotRandOuter_s, "MaxRotRandOuter");
    getStaticParam(&mIsEnableOnLand_s, "IsEnableOnLand");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
