#include "Game/Actor/Action/actionLastBossRailWarpAction.h"

#include <container/seadSafeArray.h>
#include <random/seadGlobalRandom.h>
#include <utility>
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actLastBoss.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

LastBossRailWarpAction::LastBossRailWarpAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

LastBossRailWarpAction::~LastBossRailWarpAction() = default;

bool LastBossRailWarpAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// Warp rails must have at least three points. The first three seed the candidates in rail
// order, and their maximum distance remains the cutoff for the rest of the search.
static s32 chooseWarpPoint(const ksys::map::Rail& rail, const sead::Vector3f& target,
                           s32 previous) {
    constexpr s32 num_candidates = 3;
    sead::SafeArray<s32, num_candidates> indices;
    sead::SafeArray<f32, num_candidates> distances;
    s32 num_found = 0;
    f32 max_distance_sq = 0.0f;
    const s32 count = rail.getNumPoints();
    const sead::Vector2f target_xz(target.x, target.z);
    for (s32 i = 0; i < count; ++i) {
        const auto& pos = rail.getPointTranslate(i);
        f32 distance_sq = (sead::Vector2f(pos.x, pos.z) - target_xz).squaredLength();
        if (num_found < num_candidates) {
            indices[num_found] = i;
            distances[num_found] = distance_sq;
            ++num_found;
            if (max_distance_sq < distance_sq)
                max_distance_sq = distance_sq;
            continue;
        }
        if (max_distance_sq < distance_sq)
            continue;

        s32 index = i;
        for (s32 j = 0; j < num_candidates; ++j) {
            if (distances[j] > distance_sq) {
                std::swap(distances[j], distance_sq);
                std::swap(indices[j], index);
            }
        }
    }

    s32 choice = sead::GlobalRandom::instance()->getU32(num_candidates);
    if (indices[choice] == previous)
        choice = choice < num_candidates - 1 ? choice + 1 : 0;
    return indices[choice];
}

// NON_MATCHING: Both paths share the selected point loads. The home distance threshold
// is folded into a constant, and the angle and timer stores are scheduled differently.
void LastBossRailWarpAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* cc = mActor->getCharacterController();
    if (!cc) {
        setFailed();
        return;
    }

    cc->setContactAll();
    cc->clearImpulseAccumulationDisabled(false);
    cc->clearIgnoreImpulses(false);
    if (auto* physics = mActor->getPhysics()) {
        using ksys::phys::ContactLayer;
        physics->enableContactLayer(ContactLayer::EntityGround);
        physics->enableContactLayer(ContactLayer::EntityGroundObject);
        physics->enableContactLayer(ContactLayer::EntityGroundRough);
        physics->enableContactLayer(ContactLayer::EntityGroundSmooth);
        physics->enableContactLayer(ContactLayer::EntityNPC);
        physics->enableContactLayer(ContactLayer::EntityNPC_NoHitPlayer);
        physics->enableContactLayer(ContactLayer::EntityPlayer);
        physics->enableContactLayer(ContactLayer::EntityObject);
        physics->enableContactLayer(ContactLayer::EntitySmallObject);
        physics->enableContactLayer(ContactLayer::EntityRagdoll);
    }
    uking::act::removeTgtRigidBodiesFromWorld(mActor);

    const auto* object = mActor->getMapObject();
    if (object && object->getRails_0()) {
        auto* rail = static_cast<ksys::map::Rail* const*>(object->getRails_0())[*mRailIndex_d];
        if (!rail) {
            setFailed();
            return;
        }

        const auto* boss = sead::DynamicCast<uking::act::LastBoss>(mActor);
        if (!boss || !boss->isDistSqFromHomePosAtLeast(16.0f))
            mRailPointIndex = chooseWarpPoint(*rail, *mTargetPos_d, mRailPointIndex);

        mWarpPos = rail->getPointTranslate(mRailPointIndex);
        const auto angles = rail->getPointRotate(mRailPointIndex);
        mWarpRotate = angles;
        sead::Matrix33f rotation;
        rotation.makeR(angles);
        auto up = rotation.getBase(1);
        up.normalize();
        mWarpPos += up * *mYOffset_s;
        cc->setUpDirection(up);
        up *= -cc->mGravity.length();
        cc->setGravity(up);

        mWarpTimer.reset(*mWarpTime_s < 0.0f ? 60.0f : *mWarpTime_s);
        mIsWarping = true;
    } else {
        setFailed();
    }

    mWarpProgress = 0.0f;
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
}

void LastBossRailWarpAction::leave_() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;
    cc->setContactNone();
    cc->clearImpulseAccumulationDisabled(true);
    cc->clearIgnoreImpulses(true);
    if (auto* physics = mActor->getPhysics())
        physics->disableAllContactLayers();
    if (auto* rb = cc->getRigidBody()) {
        if (auto* physics = mActor->getPhysics()) {
            rb->setContactLayerAndHandler(ksys::phys::ContactLayer::EntityHitOnlyGround,
                                          physics->getAssignedSystemGroupHandler(0));
        }
    }
}

void LastBossRailWarpAction::loadParams_() {
    getStaticParam(&mWarpTime_s, "WarpTime");
    getStaticParam(&mYOffset_s, "YOffset");
    getStaticParam(&mIsUpdateHomePos_s, "IsUpdateHomePos");
    getStaticParam(&mIsTurnToPlayer_s, "IsTurnToPlayer");
    getDynamicParam(&mRailIndex_d, "RailIndex");
    getDynamicParam(&mIsPartsActorTgOn_d, "IsPartsActorTgOn");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LastBossRailWarpAction::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
