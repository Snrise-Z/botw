#include "Game/Actor/AI/aiSeqTimeredPlusRandomTwoAction.h"
#include <random/seadGlobalRandom.h>

namespace uking::ai {

SeqTimeredPlusRandomTwoAction::SeqTimeredPlusRandomTwoAction(const InitArg& arg)
    : SeqTimeredTwoAction(arg) {}

// NON_MATCHING: pure codegen difference. The compiler keeps a tail call to the trivial
// SeqTimeredTwoAction destructor instead of branching straight to the Ai destructor.
SeqTimeredPlusRandomTwoAction::~SeqTimeredPlusRandomTwoAction() = default;

s32 SeqTimeredPlusRandomTwoAction::getFirstActionTime() const {
    return static_cast<s32>(static_cast<f32>(*mFirstActionTime_s) +
                            static_cast<f32>(*mFirstActionRandMax_s) *
                                sead::GlobalRandom::instance()->getF32());
}

s32 SeqTimeredPlusRandomTwoAction::getSecondActionTime() const {
    return static_cast<s32>(static_cast<f32>(*mSecondActionTime_s) +
                            static_cast<f32>(*mSecondActionRandMax_s) *
                                sead::GlobalRandom::instance()->getF32());
}

bool SeqTimeredPlusRandomTwoAction::init_(sead::Heap* heap) {
    return SeqTimeredTwoAction::init_(heap);
}

void SeqTimeredPlusRandomTwoAction::enter_(ksys::act::ai::InlineParamPack* params) {
    SeqTimeredTwoAction::enter_(params);
}

void SeqTimeredPlusRandomTwoAction::leave_() {
    SeqTimeredTwoAction::leave_();
}

void SeqTimeredPlusRandomTwoAction::loadParams_() {
    SeqTimeredTwoAction::loadParams_();
    getStaticParam(&mFirstActionRandMax_s, "FirstActionRandMax");
    getStaticParam(&mSecondActionRandMax_s, "SecondActionRandMax");
}

void SeqTimeredPlusRandomTwoAction::calc_() {
    SeqTimeredTwoAction::calc_();
}

}  // namespace uking::ai
