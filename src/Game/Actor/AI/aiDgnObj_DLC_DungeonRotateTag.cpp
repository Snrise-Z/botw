#include "Game/Actor/AI/aiDgnObj_DLC_DungeonRotateTag.h"

#include "Game/GearMgr.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

DgnObj_DLC_DungeonRotateTag::DgnObj_DLC_DungeonRotateTag(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

DgnObj_DLC_DungeonRotateTag::~DgnObj_DLC_DungeonRotateTag() = default;

bool DgnObj_DLC_DungeonRotateTag::init_(sead::Heap* heap) {
    if (auto* gear_mgr = GearMgr::instance())
        gear_mgr->registerRotationSpeed(*mGearRatio_m);

    if (*mRegistFromBeginning_m)
        registerToGearMgr();

    return true;
}

void DgnObj_DLC_DungeonRotateTag::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("待機");
}

void DgnObj_DLC_DungeonRotateTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DgnObj_DLC_DungeonRotateTag::calc_() {
    auto* gear_mgr = GearMgr::instance();
    if (!gear_mgr)
        return;

    auto* actor = mActor;
    if (!actor)
        return;

    const bool registered = gear_mgr->isActorRegistered(actor);
    if (actor->hasPlacementLinkForBasicSig()) {
        const bool has_sig = actor->checkBasicSig();
        if (registered) {
            if (!has_sig)
                unregisterFromGearMgr();
        } else if (has_sig) {
            registerToGearMgr();
        }
    }

    if (registered) {
        if (isCurrentChild("待機")) {
            if (!(gear_mgr->getFlags(gear_mgr->getDirection() ^ 1) & 4))
                changeChild("回転");
        }
    } else {
        if (isCurrentChild("回転"))
            changeChild("待機");
    }
}

void DgnObj_DLC_DungeonRotateTag::registerToGearMgr() {
    auto* gear_mgr = GearMgr::instance();
    if (!gear_mgr || !mActor)
        return;

    gear_mgr->registerActor(mActor, false);
    *mRotationOffset_a = gear_mgr->getAngle();
}

void DgnObj_DLC_DungeonRotateTag::unregisterFromGearMgr() {
    auto* gear_mgr = GearMgr::instance();
    if (!gear_mgr || !mActor)
        return;

    gear_mgr->unregisterActor(mActor);
}

void DgnObj_DLC_DungeonRotateTag::loadParams_() {
    getMapUnitParam(&mGearRatio_m, "GearRatio");
    getMapUnitParam(&mRegistFromBeginning_m, "RegistFromBeginning");
    getAITreeVariable(&mRotationOffset_a, "RotationOffset");
}

}  // namespace uking::ai
