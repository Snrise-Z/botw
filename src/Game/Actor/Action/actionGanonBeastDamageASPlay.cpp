#include "Game/Actor/Action/actionGanonBeastDamageASPlay.h"

namespace uking::action {

GanonBeastDamageASPlay::GanonBeastDamageASPlay(const InitArg& arg) : ForkASPlayBase(arg) {}

GanonBeastDamageASPlay::~GanonBeastDamageASPlay() = default;

const char* GanonBeastDamageASPlay::getASName() {
    if (*mIsStateChange_s) {
        switch (*mLastDamageWeakPointIdx_a) {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
            return "Damage";
        case 1:
        case 13:
            return "DamageB";
        case 7:
        case 12:
        case 14:
        case 15:
        case 16:
            return "DamageF";
        }
    } else {
        switch (*mLastDamageWeakPointIdx_a) {
        case 0:
        case 4:
        case 6:
        case 9:
        case 10:
            return "DamageL";
        case 1:
        case 13:
            return "DamageB";
        case 7:
        case 12:
        case 14:
        case 15:
        case 16:
            return "DamageF";
        }
    }
    return "DamageR";
}

bool GanonBeastDamageASPlay::init_(sead::Heap* heap) {
    return ForkASPlayBase::init_(heap);
}

void GanonBeastDamageASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkASPlayBase::enter_(params);
}

void GanonBeastDamageASPlay::leave_() {
    ForkASPlayBase::leave_();
}

void GanonBeastDamageASPlay::loadParams_() {
    ForkASPlayBase::loadParams_();
    getStaticParam(&mIsStateChange_s, "IsStateChange");
    getAITreeVariable(&mLastDamageWeakPointIdx_a, "LastDamageWeakPointIdx");
}

void GanonBeastDamageASPlay::calc_() {
    ForkASPlayBase::calc_();
}

}  // namespace uking::action
