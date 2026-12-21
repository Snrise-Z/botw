#include "Game/Actor/AI/aiPriestBossBeamExplode.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actBeamBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message the beam receivers handle to stop a beam (shared with the guardian beams).
static constexpr u32 cBeamStopMessageType = 0x08000039;

PriestBossBeamExplode::PriestBossBeamExplode(const InitArg& arg) : BeamExplodeEitherHit(arg) {}

PriestBossBeamExplode::~PriestBossBeamExplode() = default;

bool PriestBossBeamExplode::init_(sead::Heap* heap) {
    return BeamExplodeEitherHit::init_(heap);
}

void PriestBossBeamExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    BeamExplodeEitherHit::enter_(params);
}

void PriestBossBeamExplode::leave_() {
    BeamExplodeEitherHit::leave_();
}

void PriestBossBeamExplode::loadParams_() {
    BeamExplodeEitherHit::loadParams_();
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mMaxDistanceChangeableBorder_s, "MaxDistanceChangeableBorder");
    getStaticParam(&mMaxDistanceChangeableRevise_s, "MaxDistanceChangeableRevise");
}

void PriestBossBeamExplode::calc_() {
    BeamExplodeEitherHit::calc_();

    if (!isCurrentChild("着弾前"))
        return;

    auto* beam = sead::DynamicCast<uking::act::BeamBase>(mActor);
    if (!beam)
        return;

    // The beam explodes early once it has travelled too far from the point where it was
    // supposed to hit: either from the player it was aimed at, or from the actor that fired it.
    const sead::Vector3f tail_pos = beam->getTailPos();
    const sead::Vector3f player_pos = uking::act::getPlayerPosition();
    const f32 distance_to_player = (tail_pos - player_pos).length();

    const f32 max_distance =
        distance_to_player <= static_cast<f32>(*mMaxDistanceChangeableBorder_s) ?
            static_cast<f32>(*mMaxDistanceChangeableBorder_s + *mMaxDistanceChangeableRevise_s) :
            distance_to_player + static_cast<f32>(*mMaxDistanceChangeableRevise_s);

    if ((mActor->getMtx().getTranslation() - tail_pos).length() >= max_distance)
        onPreImpactEnd();
}

bool PriestBossBeamExplode::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cBeamStopMessageType && isCurrentChild("着弾前"))
        onPreImpactEnd();

    return true;
}

}  // namespace uking::ai
