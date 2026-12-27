#include "Game/Actor/Horse/AI/aiHorseEscapeRouteRailAI.h"

#include "Game/Actor/Horse/actHorseBase.h"
#include "Game/Actor/actRideable.h"
#include "Game/Actor/actWildHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

HorseEscapeRouteRailAI::HorseEscapeRouteRailAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseEscapeRouteRailAI::~HorseEscapeRouteRailAI() = default;

bool HorseEscapeRouteRailAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

static const ksys::map::RailConnectablePoint* findNearestEscapePoint(act::HorseBase* horse,
                                                                     const sead::Vector3f& pos) {
    auto* horse_rail = horse ? horse->mRail : nullptr;
    if (!horse_rail || !horse_rail->isConnectable())
        return nullptr;

    const auto* rail = horse_rail;
    const auto distance_sq = [&](s32 index) {
        const auto& point = rail->getPointTranslate(index);
        const f32 dx = point.x - pos.x;
        const f32 dz = point.z - pos.z;
        return dx * dx + dz * dz;
    };

    const s32 count = rail->getNumPoints();
    s32 nearest = 0;
    f32 min_distance_sq = distance_sq(0);
    for (s32 i = 1; i < count; ++i) {
        const f32 distance = distance_sq(i);
        if (distance < min_distance_sq) {
            min_distance_sq = distance;
            nearest = i;
        }
    }
    return static_cast<const ksys::map::RailConnectablePoint*>(rail->getPoint(nearest));
}

void HorseEscapeRouteRailAI::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* horse = sead::DynamicCast<act::HorseBase>(mActor);
    sead::Vector3f pos;
    mActor->getMtx().getTranslation(pos);
    sead::Vector3f dir;
    dir.setSub(pos, *mTargetPos_d);
    if (dir.normalize() == 0.0f)
        mActor->getMtx().getBase(dir, 2);

    if (const auto* point = findNearestEscapePoint(horse, pos))
        mRailMover.initFromPoint(point, &dir);
    else
        mRailMover.initFromPos(pos, &dir);

    changeToMoveToTargetPos(true);
    mNumTargetsReached = 0;
}

// NON_MATCHING: The final zero argument of setAnimalGear is passed as a 32-bit value rather
// than a 64-bit value. Both zero the entire argument register.
void HorseEscapeRouteRailAI::changeToMoveToTargetPos(bool reset) {
    if (!mRailMover.hasRail()) {
        sead::Vector3f pos;
        mActor->getMtx().getTranslation(pos);
        sead::Vector3f dir;
        mActor->getMtx().getBase(dir, 2);
        mRailMover.initFromPos(pos, &dir);
    }

    if (reset) {
        if (auto* rideable = mActor->getRideable())
            setAnimalGear(rideable, 0, 0);
        if (auto* nav_mesh = mActor->getNavMeshCharacter())
            nav_mesh->resetSearchResult();
    }

    ksys::act::ai::InlineParamPack params;
    params.addVec3(mRailMover.getCurrentPosition(), "TargetPos", -1);
    changeChild("指定位置に移動", &params);
}

void HorseEscapeRouteRailAI::calc_() {
    auto* child = getCurrentChild();
    // The original queries the active child name but handles its result regardless of the name.
    child->getName();
    if (child->isFailed()) {
        setFailed();
    } else if (child->isFinished()) {
        if (++mNumTargetsReached < *mCount_s) {
            mRailMover.advance(*mUpdatePosDistance_s);
            changeToMoveToTargetPos(false);
        } else {
            setFinished();
        }
    }
}

void HorseEscapeRouteRailAI::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseEscapeRouteRailAI::loadParams_() {
    getStaticParam(&mCount_s, "Count");
    getStaticParam(&mUpdatePosDistance_s, "UpdatePosDistance");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
