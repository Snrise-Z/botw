#include "Game/Actor/Action/actionDungeonMoveReset.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

DungeonMoveReset::DungeonMoveReset(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DungeonMoveReset::~DungeonMoveReset() = default;

bool DungeonMoveReset::init_(sead::Heap*) {
    mBodyGroup = mActor->getFieldBodyGroup();
    if (!mActor->getMapObjIter().tryGetParamIntByKey(&mFieldBodyGroupIdx, "FieldBodyGroup"))
        mFieldBodyGroupIdx = -1;
    mTransformIndex = *mInitDgnPriority_m;
    return true;
}

void DungeonMoveReset::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void DungeonMoveReset::leave_() {
    ksys::act::ai::Action::leave_();
}

void DungeonMoveReset::loadParams_() {
    getStaticParam(&mAccel_s, "Accel");
    getDynamicParam(&mDynMoveDis_d, "DynMoveDis");
    getDynamicParam(&mDynMoveSpeed_d, "DynMoveSpeed");
    getMapUnitParam(&mInitDgnPriority_m, "InitDgnPriority");
}

void DungeonMoveReset::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
