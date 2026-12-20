#include "Game/Actor/Action/actionForkASTrgEmitShockWavePos.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkASTrgEmitShockWavePos::ForkASTrgEmitShockWavePos(const InitArg& arg) : ForkEmitShockWave(arg) {}

ForkASTrgEmitShockWavePos::~ForkASTrgEmitShockWavePos() = default;

bool ForkASTrgEmitShockWavePos::init_(sead::Heap* heap) {
    return ForkEmitShockWave::init_(heap);
}

void ForkASTrgEmitShockWavePos::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkEmitShockWave::enter_(params);
}

void ForkASTrgEmitShockWavePos::leave_() {
    ForkEmitShockWave::leave_();
}

void ForkASTrgEmitShockWavePos::loadParams_() {
    ForkEmitShockWave::loadParams_();
    getStaticParam(&mOffsetPos_s, "OffsetPos");
}

void ForkASTrgEmitShockWavePos::calc_() {
    ForkEmitShockWave::calc_();
}

bool ForkASTrgEmitShockWavePos::getEmitMtx(sead::Matrix34f* mtx) {
    if (!uking::ai::checkASTriggerEvent(mActor, 0x3b, nullptr, 0, 0))
        return false;

    const sead::Matrix34f& actor_mtx = mActor->getMtx();
    const sead::Vector3f translation = actor_mtx * *mOffsetPos_s;
    *mtx = actor_mtx;
    mtx->setTranslation(translation);
    return true;
}

}  // namespace uking::action
