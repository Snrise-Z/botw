#include "Game/Actor/Action/actionBackToRailFromLava.h"

#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapRail.h"
#include "KingSystem/Map/mapRailMover.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

BackToRailFromLava::BackToRailFromLava(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BackToRailFromLava::~BackToRailFromLava() = default;

bool BackToRailFromLava::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BackToRailFromLava::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getASList()->applyPartialAnmBoneTargets();
    mActor->getASList()->resetSequence(2, 0, true);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);

    if (auto* cc = mActor->getCharacterController()) {
        cc->setContactNone();
        cc->setFixed(false);
    }

    if (mActor->getMaterial() != static_cast<s32>(ksys::phys::Material::Lava) ||
        !mActor->getInWater().load()) {
        setFailed();
        return;
    }

    if (auto* rail = ksys::map::findLinkedRail(mActor, 0)) {
        const s32 num_points = rail->getNumPoints();
        if (num_points <= 0) {
            setFailed();
            return;
        }

        // Find the point on the rail that lies closest to the actor.
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        sead::Vector3f nearest = rail->calcTranslate(0.0f);
        f32 nearest_dist = (nearest - pos).length();

        for (s32 i = 0; i < num_points; ++i) {
            const f32 dist = (rail->calcTranslate(static_cast<f32>(i)) - pos).length();
            if (dist < nearest_dist) {
                nearest_dist = dist;
                nearest = rail->calcTranslate(static_cast<f32>(i));
            }
        }

        auto* cc = mActor->getCharacterController();
        if (cc) {
            warpActorToPosition(cc, nearest);
            setFinished();
            return;
        }
    }

    setFailed();
}

void BackToRailFromLava::leave_() {
    ksys::act::ai::Action::leave_();
}

void BackToRailFromLava::loadParams_() {}

void BackToRailFromLava::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
