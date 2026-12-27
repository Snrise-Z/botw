#include "Game/Actor/Action/actionHorseFollowBase.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::action {

namespace {

void updateRadiusScale(ksys::phys::NavMeshCharacter* nav, f32 scale) {
    if (sead::Mathf::isNan(scale) || sead::Mathf::abs(scale) > sead::Mathf::maxNumber())
        return;
    if (nav->getSearchRadiusScale() != scale)
        nav->setSearchRadiusScale(scale);
}

}  // namespace

HorseFollowBase::HorseFollowBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HorseFollowBase::~HorseFollowBase() = default;

bool HorseFollowBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HorseFollowBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    mNavMeshTargetIdx = -1;
    mSavedRadiusScale = 0.0f;
    if (auto* nav = mActor->getNavMeshCharacter()) {
        if (!*mIsAvoidNavMeshActor_s) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(getLeaderLink(), &accessor);
            if (auto* target = accessor.getNavMeshCharacter())
                mNavMeshTargetIdx = nav->addTarget(target);
        }
        if (*mNavMeshCharacterRadiusScale_s != 1.0f) {
            mSavedRadiusScale = nav->getSearchRadiusScale();
            updateRadiusScale(nav, mSavedRadiusScale * *mNavMeshCharacterRadiusScale_s);
        }
    }
    mWaitDistanceIncrease = 0.0f;
    mTurnFlags = 0;
}

void HorseFollowBase::leave_() {
    if (auto* nav = mActor->getNavMeshCharacter()) {
        if (mNavMeshTargetIdx >= 0)
            nav->popTarget();
        if (mSavedRadiusScale != 0.0f)
            updateRadiusScale(nav, mSavedRadiusScale);
        nav->clearDesiredVelocity();
    }
}

void HorseFollowBase::loadParams_() {
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mWaitDistanceToLeader_s, "WaitDistanceToLeader");
    getStaticParam(&mGear1DistanceToLeader_s, "Gear1DistanceToLeader");
    getStaticParam(&mGear2DistanceToLeader_s, "Gear2DistanceToLeader");
    getStaticParam(&mGear3DistanceToLeader_s, "Gear3DistanceToLeader");
    getStaticParam(&mDistanceFactorAtGearDown_s, "DistanceFactorAtGearDown");
    getStaticParam(&mWaitDistanceIncreaseDistance_s, "WaitDistanceIncreaseDistance");
    getStaticParam(&mWaitDistanceIncreasePerFrame_s, "WaitDistanceIncreasePerFrame");
    getStaticParam(&mAutoStopAndTurnDistance_s, "AutoStopAndTurnDistance");
    getStaticParam(&mDesiredDirAngleDeltaSecMax_s, "DesiredDirAngleDeltaSecMax");
    getStaticParam(&mNavMeshCharacterRadiusScale_s, "NavMeshCharacterRadiusScale");
    getStaticParam(&mCanUseHorseGearInput_s, "CanUseHorseGearInput");
    getStaticParam(&mIsAutoGearDownEnabled_s, "IsAutoGearDownEnabled");
    getStaticParam(&mIsEndAtAutoStop_s, "IsEndAtAutoStop");
    getStaticParam(&mUseMinRadius_s, "UseMinRadius");
    getStaticParam(&mIsAvoidNavMeshActor_s, "IsAvoidNavMeshActor");
    getStaticParam(&mIsTargetPosEqualToLeaderPos_s, "IsTargetPosEqualToLeaderPos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void HorseFollowBase::calc_() {
    ksys::act::ai::Action::calc_();
}

f32 HorseFollowBase::getDistanceKept() {
    return 0.0f;
}

ksys::act::BaseProcLink* HorseFollowBase::getLeaderLink() {
    return &uking::ai::sEmptyTargetLink;
}

void HorseFollowBase::onRequestGear(const s32* gear) {}

}  // namespace uking::action
