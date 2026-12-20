#include "Game/Actor/Action/actionForkASTrgEmitChmFieldPos.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkASTrgEmitChmFieldPos::ForkASTrgEmitChmFieldPos(const InitArg& arg)
    : ForkTrgEmitChmFieldBase(arg) {}

ForkASTrgEmitChmFieldPos::~ForkASTrgEmitChmFieldPos() = default;

bool ForkASTrgEmitChmFieldPos::init_(sead::Heap* heap) {
    return ForkTrgEmitChmFieldBase::init_(heap);
}

void ForkASTrgEmitChmFieldPos::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkTrgEmitChmFieldBase::enter_(params);
}

void ForkASTrgEmitChmFieldPos::leave_() {
    ForkTrgEmitChmFieldBase::leave_();
}

void ForkASTrgEmitChmFieldPos::loadParams_() {
    ForkTrgEmitChmFieldBase::loadParams_();
    getStaticParam(&mOffsetPos_s, "OffsetPos");
}

void ForkASTrgEmitChmFieldPos::calc_() {
    ForkTrgEmitChmFieldBase::calc_();
}

bool ForkASTrgEmitChmFieldPos::getEmitMtx(sead::Matrix34f* mtx) {
    if (!uking::ai::checkASTriggerEvent(mActor, 0x47, nullptr, 0, 0))
        return false;

    const sead::Matrix34f& actor_mtx = mActor->getMtx();
    const sead::Vector3f translation = actor_mtx * *mOffsetPos_s;
    *mtx = actor_mtx;
    mtx->setTranslation(translation);
    return true;
}

}  // namespace uking::action
