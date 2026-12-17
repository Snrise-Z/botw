#include "Game/Actor/AI/aiAssassinRoot.h"

#include "Game/Actor/actDynamicActor.h"
#include "Game/AutoPlacement/AutoPlacementMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

AssassinRoot::AssassinRoot(const InitArg& arg) : NPCRoot(arg) {}

AssassinRoot::~AssassinRoot() {
    // Destroy the route explicitly; the implicit destruction is elided otherwise, which also
    // removes the vtable update a non-trivial destructor would perform.
    mTravelerRoute.~TravelerRoute();
}

// NON_MATCHING: register allocation only; the actor pointer is reloaded for the final store
// instead of being kept live.
bool AssassinRoot::init_(sead::Heap* heap) {
    NPCRoot::init_(heap);

    if (sead::IsDerivedFrom<ksys::act::Actor>(mActor)) {
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        if (mTravelerRoute.initFromPos(pos))
            static_cast<uking::act::DynamicActor*>(mActor)->mTravelerRoute = &mTravelerRoute;
    }

    return true;
}

void AssassinRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    NPCRoot::enter_(params);
}

void AssassinRoot::calc_() {
    NPCRoot::calc_();

    const sead::Vector3f pos = mActor->getMtx().getTranslation();
    if (auto* mgr = AutoPlacementMgr::instance()) {
        if (mgr->isNonAutoPlacement(pos, true) && mgr->isPosInNonAutoPlacementArea(pos, 0)) {
            mActor->deleteEx(ksys::act::Actor::DeleteType::Normal,
                             ksys::act::BaseProc::DeleteReason::Normal, nullptr);
        }
    }
}

void AssassinRoot::leave_() {
    NPCRoot::leave_();
}

void AssassinRoot::loadParams_() {
    NPCRoot::loadParams_();
    getStaticParam(&mChangeDistance_s, "ChangeDistance");
    getMapUnitParam(&mEquipItem1_m, "EquipItem1");
    getMapUnitParam(&mEquipItem2_m, "EquipItem2");
    getMapUnitParam(&mEquipItem3_m, "EquipItem3");
    getMapUnitParam(&mEquipItem4_m, "EquipItem4");
    getMapUnitParam(&mRideHorseName_m, "RideHorseName");
}

// NON_MATCHING: register allocation only; the actor pointer is reloaded instead of being kept
// live in a register.
void AssassinRoot::onPreDelete() {
    if (sead::IsDerivedFrom<ksys::act::Actor>(mActor)) {
        auto* dynamic = static_cast<uking::act::DynamicActor*>(mActor);
        if (dynamic->mTravelerRoute == &mTravelerRoute)
            dynamic->mTravelerRoute = nullptr;
    }
}

bool AssassinRoot::hasPreDeleteCb() {
    return true;
}

}  // namespace uking::ai
