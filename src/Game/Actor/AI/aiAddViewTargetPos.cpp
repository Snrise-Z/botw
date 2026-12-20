#include "Game/Actor/AI/aiAddViewTargetPos.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

AddViewTargetPos::AddViewTargetPos(const InitArg& arg) : AddViewTarget(arg) {}

AddViewTargetPos::~AddViewTargetPos() = default;

bool AddViewTargetPos::init_(sead::Heap* heap) {
    return AddViewTarget::init_(heap);
}

void AddViewTargetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    AddViewTarget::enter_(params);
}

void AddViewTargetPos::calc_() {
    AddViewTarget::calc_();
}

void AddViewTargetPos::leave_() {
    AddViewTarget::leave_();
}

void AddViewTargetPos::getViewTargetPos(sead::Vector3f* pos) const {
    *pos = *getEnemyTargetAttentionPos(getActor());
}

void AddViewTargetPos::loadParams_() {
    AddViewTarget::loadParams_();
}

}  // namespace uking::ai
