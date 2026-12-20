#include "Game/Actor/AI/aiBeamosCarried.h"

#include <prim/seadRuntimeTypeInfo.h>

namespace uking::ai {

BeamosCarried::BeamosCarried(const InitArg& arg) : AddCarried(arg) {}

// NON_MATCHING: the compiler re-tests the decremented reference count instead of reusing the
// result of the decrement to branch; the values, stores and calls are identical.
BeamosCarried::~BeamosCarried() {
    if (mBeamActorLinkSlot) {
        auto* link = *mBeamActorLinkSlot;
        if (sead::IsDerivedFrom<BeamActorLink>(link)) {
            if (link->mRefCount > 0 && --link->mRefCount == 0) {
                *mBeamActorLinkSlot = nullptr;
                delete link;
            }
        }
        mBeamActorLinkSlot = nullptr;
    }
}

bool BeamosCarried::init_(sead::Heap* heap) {
    if (!AddCarried::init_(heap))
        return false;

    return acquireOrCreateBeamActorLink(mBeamActorLinkSlot, heap,
                                        static_cast<BeamActorLink**>(mBeamActorLink_a));
}

void BeamosCarried::enter_(ksys::act::ai::InlineParamPack* params) {
    AddCarried::enter_(params);
}

void BeamosCarried::calc_() {
    AddCarriedBase::calc_();
}

void BeamosCarried::leave_() {
    AddCarried::leave_();
}

void BeamosCarried::loadParams_() {
    AddCarried::loadParams_();
    getAITreeVariable(&mBeamActorLink_a, "BeamActorLink");
}

}  // namespace uking::ai
