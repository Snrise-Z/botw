#include "Game/Actor/Action/actionForkEndByDistance.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkEndByDistance::ForkEndByDistance(const InitArg& arg) : Fork(arg) {}

ForkEndByDistance::~ForkEndByDistance() = default;

bool ForkEndByDistance::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkEndByDistance::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);
}

void ForkEndByDistance::leave_() {
    Fork::leave_();
}

void ForkEndByDistance::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mEndMode_s, "EndMode");
    getStaticParam(&mEndDist_s, "EndDist");
    getStaticParam(&mIsOnlyXZ_s, "IsOnlyXZ");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: the original loads the actor position's Z coordinate inside each branch and keeps
// it in an integer register, while ours hoists that load out of the branch and loads it straight
// into a float register; the arithmetic, the branches and the calls are identical.
void ForkEndByDistance::calc_() {
    Fork::calc_();

    ksys::act::Actor* actor = getActor();
    const sead::Vector3f pos = actor->getMtx().getTranslation();
    const sead::Vector3f& target_pos = *mTargetPos_d;
    const f32 dx = pos.x - target_pos.x;
    f32 dist;
    if (*mIsOnlyXZ_s) {
        const f32 dz = pos.z - target_pos.z;
        dist = sead::Mathf::sqrt(dx * dx + dz * dz);
    } else {
        const f32 dy = pos.y - target_pos.y;
        const f32 dz = pos.z - target_pos.z;
        dist = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
    }

    const f32 end_dist = uking::act::getWeaponAttackRange(actor, *mWeaponIdx_s) + *mEndDist_s;

    if (*mEndMode_s == 0) {
        if (dist <= end_dist)
            setEndState();
    } else if (dist >= end_dist) {
        setEndState();
    }
}

}  // namespace uking::action
