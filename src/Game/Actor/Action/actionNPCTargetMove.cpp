#include "Game/Actor/Action/actionNPCTargetMove.h"

namespace uking::action {

namespace {
constexpr f32 cTurnProportionalGain = 0.6f;
constexpr f32 cTurnIntegralGain = 0.15f;
constexpr f32 cTurnDerivativeGain = 0.002f;
constexpr f32 cTurnFilterRate = 0.4f;
}  // namespace

NPCTargetMove::NPCTargetMove(const InitArg& arg)
    : RandomMoveAction(arg),
      mTurnPID{&cTurnProportionalGain, &cTurnIntegralGain, &cTurnDerivativeGain},
      mTurnFilter{&cTurnFilterRate} {}

NPCTargetMove::~NPCTargetMove() = default;

bool NPCTargetMove::init_(sead::Heap* heap) {
    return RandomMoveAction::init_(heap);
}

void NPCTargetMove::enter_(ksys::act::ai::InlineParamPack* params) {
    RandomMoveAction::enter_(params);
}

void NPCTargetMove::leave_() {
    RandomMoveAction::leave_();
}

s32 NPCTargetMove::collectTargetPosCandidates(TargetPosCandidateList* list,
                                              ksys::phys::NavMeshCharacter* nav_mesh) {
    list->add(*mTargetPos_d);
    return *mUpdateTargetPosInterval_s;
}

void NPCTargetMove::loadParams_() {
    RandomMoveAction::loadParams_();
    getStaticParam(&mUpdateTargetPosInterval_s, "UpdateTargetPosInterval");
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mStopTime_s, "StopTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRunGoalDistance_s, "RunGoalDistance");
    getStaticParam(&mDistOnFailure_s, "DistOnFailure");
    getStaticParam(&mIsPathOptimization_s, "IsPathOptimization");
    getStaticParam(&mIsShelterFromRain_s, "IsShelterFromRain");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void NPCTargetMove::playMoveAS() {
    playAS(mASKeyName_s.cstr(), true, 0, 0, -1.0f);
}

sead::SafeString NPCTargetMove::getMoveASName() const {
    return mASKeyName_s;
}

void NPCTargetMove::calc_() {
    RandomMoveAction::calc_();
}

}  // namespace uking::action
