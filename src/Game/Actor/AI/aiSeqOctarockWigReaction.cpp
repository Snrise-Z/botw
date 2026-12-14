#include "Game/Actor/AI/aiSeqOctarockWigReaction.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SeqOctarockWigReaction::SeqOctarockWigReaction(const InitArg& arg) : SeqThreeAction(arg) {}

SeqOctarockWigReaction::~SeqOctarockWigReaction() = default;

bool SeqOctarockWigReaction::init_(sead::Heap* heap) {
    return SeqThreeAction::init_(heap);
}

void SeqOctarockWigReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqThreeAction::enter_(params);
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsWigReaction);
}

void SeqOctarockWigReaction::calc_() {
    SeqThreeAction::calc_();
}

void SeqOctarockWigReaction::leave_() {
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsWigReaction);
    SeqThreeAction::leave_();
}

void SeqOctarockWigReaction::loadParams_() {
    SeqThreeAction::loadParams_();
}

}  // namespace uking::ai
