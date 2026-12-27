#include "Game/Actor/actPhysBoneChainLegIk.h"

#include "KingSystem/Physics/Rig/physBoneChain.h"
#include "KingSystem/System/VFR.h"

namespace uking::act {

PhysBoneChainLegIk* PhysBoneChainLegIk::create(sead::Heap* heap, const InitArg& arg) {
    auto* ik = new (heap, 8) PhysBoneChainLegIk;
    if (ik && !ik->init(heap, arg)) {
        delete ik;
        return nullptr;
    }
    return ik;
}

void PhysBoneChainLegIk::stepWeightTowardTarget(bool enabled) {
    if (!enabled) {
        const f32 step = mDisableRate * ksys::VFR::instance()->getDeltaFrame();
        sead::Mathf::chase(&mWeight, 0.0f, step);
    } else {
        const f32 step = mEnableRate * ksys::VFR::instance()->getDeltaFrame();
        sead::Mathf::chase(&mWeight, mTargetWeight, step);
    }
}

PhysBoneChainLegIk::~PhysBoneChainLegIk() {
    delete mBoneChain;
}

}  // namespace uking::act
