#include "Game/Actor/Action/actionForceRagdollOffWaterFloatFreeze.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actCRBOffsetUnit.h"
#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/AS/ASList.h"

namespace uking::action {

ForceRagdollOffWaterFloatFreeze::ForceRagdollOffWaterFloatFreeze(const InitArg& arg)
    : WaterFloatFreeze(arg) {}

ForceRagdollOffWaterFloatFreeze::~ForceRagdollOffWaterFloatFreeze() {
    if (!mCRBOffsetUnit)
        return;

    auto* unit = sead::DynamicCast<uking::CRBOffsetUnit>(*mCRBOffsetUnit);
    if (unit && unit->mRefCount > 0) {
        --unit->mRefCount;
        if (unit->mRefCount < 1) {
            *mCRBOffsetUnit = nullptr;
            delete unit;
        }
    }
    mCRBOffsetUnit = nullptr;
}

bool ForceRagdollOffWaterFloatFreeze::init_(sead::Heap* heap) {
    if (!WaterFloatFreeze::init_(heap))
        return false;

    // This action assumes the AI tree supplies a valid cell and acquisition succeeds.
    acquireCRBOffsetUnit(&mCRBOffsetUnit, heap, mCRBOffsetUnit_a);
    if (auto* unit = sead::DynamicCast<uking::CRBOffsetUnit>(*mCRBOffsetUnit))
        unit->initBoneHandle("Skl_Root");
    return true;
}

void ForceRagdollOffWaterFloatFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    WaterFloatFreeze::enter_(params);

    if (auto* actor = sead::DynamicCast<uking::act::DynamicActor>(mActor))
        actor->setRagdollMode(false);

    if (auto* as_list = mActor->getASList())
        as_list->syncSequenceFrame(0, 0, 0.0f);

    if (auto* unit = sead::DynamicCast<uking::CRBOffsetUnit>(*mCRBOffsetUnit))
        unit->mBoneHandle.getMtx() = sead::Matrix34f::ident;
}

void ForceRagdollOffWaterFloatFreeze::loadParams_() {
    WaterFloatFreeze::loadParams_();
    getAITreeVariable(&mCRBOffsetUnit_a, "CRBOffsetUnit");
}

}  // namespace uking::action
