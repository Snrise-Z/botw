#include "Game/Actor/AI/aiEscapeFromTargetFrontRandomDir.h"

#include <random/seadGlobalRandom.h>

namespace uking::ai {

EscapeFromTargetFrontRandomDir::EscapeFromTargetFrontRandomDir(const InitArg& arg)
    : EscapeFromTargetFront(arg) {}

EscapeFromTargetFrontRandomDir::~EscapeFromTargetFrontRandomDir() = default;

bool EscapeFromTargetFrontRandomDir::init_(sead::Heap* heap) {
    return EscapeFromTargetFront::init_(heap);
}

void EscapeFromTargetFrontRandomDir::enter_(ksys::act::ai::InlineParamPack* params) {
    EscapeFromTargetFront::enter_(params);
}

void EscapeFromTargetFrontRandomDir::calc_() {
    EscapeFromTargetFront::calc_();
}

void EscapeFromTargetFrontRandomDir::leave_() {
    EscapeFromTargetFront::leave_();
}

void EscapeFromTargetFrontRandomDir::loadParams_() {
    EscapeFromTargetFront::loadParams_();
    getStaticParam(&mInverseDirRatio_s, "InverseDirRatio");
}

s32 EscapeFromTargetFrontRandomDir::getEscapeSide() {
    s32 side = EscapeFromTargetFront::getEscapeSide();
    if (static_cast<s32>(sead::GlobalRandom::instance()->getU32(100)) < *mInverseDirRatio_s)
        side = -side;
    return side;
}

}  // namespace uking::ai
