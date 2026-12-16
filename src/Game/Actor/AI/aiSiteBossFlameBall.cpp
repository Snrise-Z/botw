#include "Game/Actor/AI/aiSiteBossFlameBall.h"

namespace uking::ai {

// NON_MATCHING: pure codegen difference. The compiler emits the base constructor call for the
// C1 alias of GanonFlameBall's constructor instead of the C2 symbol the original references;
// the two symbols are aliased to the same function.
SiteBossFlameBall::SiteBossFlameBall(const InitArg& arg) : GanonFlameBall(arg) {}

SiteBossFlameBall::~SiteBossFlameBall() = default;

bool SiteBossFlameBall::init_(sead::Heap* heap) {
    return GanonFlameBall::init_(heap);
}

void SiteBossFlameBall::enter_(ksys::act::ai::InlineParamPack* params) {
    GanonFlameBall::enter_(params);
}

void SiteBossFlameBall::leave_() {
    GanonFlameBall::leave_();
}

void SiteBossFlameBall::loadParams_() {
    GanonFlameBall::loadParams_();
    getStaticParam(&mChemicalIndex_s, "ChemicalIndex");
    getStaticParam(&mAtAttr_s, "AtAttr");
    getStaticParam(&mMoveSpeed_s, "MoveSpeed");
    getStaticParam(&mMoveOffset_s, "MoveOffset");
    getStaticParam(&mCountOffset_s, "CountOffset");
    getStaticParam(&mIsInfluence_s, "IsInfluence");
    getMapUnitParam(&mCount_m, "Count");
    getMapUnitParam(&mPosOffset_m, "PosOffset");
}

}  // namespace uking::ai
