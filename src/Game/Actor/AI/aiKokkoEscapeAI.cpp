#include "Game/Actor/AI/aiKokkoEscapeAI.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

KokkoEscapeAI::KokkoEscapeAI(const InitArg& arg) : AnimalEscapeAI(arg) {}

KokkoEscapeAI::~KokkoEscapeAI() = default;

bool KokkoEscapeAI::init_(sead::Heap* heap) {
    return AnimalEscapeAI::init_(heap);
}

void KokkoEscapeAI::enter_(ksys::act::ai::InlineParamPack* params) {
    // The base class adds the escape child parameters while entering, so the Kokko has to
    // report that it jumps for the duration of the call.
    mIsJump = true;
    AnimalEscapeAI::enter_(params);
    mIsJump = false;
}

void KokkoEscapeAI::calc_() {
    AnimalEscapeAI::calc_();
}

void KokkoEscapeAI::leave_() {
    AnimalEscapeAI::leave_();
}

void KokkoEscapeAI::loadParams_() {
    AnimalEscapeAI::loadParams_();
}

void KokkoEscapeAI::addEscapeChildParams(ksys::act::ai::InlineParamPack* params) {
    params->addBool(mIsJump, "IsJump", -1);
}

}  // namespace uking::ai
