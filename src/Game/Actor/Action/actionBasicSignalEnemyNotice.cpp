#include "Game/Actor/Action/actionBasicSignalEnemyNotice.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

BasicSignalEnemyNotice::BasicSignalEnemyNotice(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BasicSignalEnemyNotice::~BasicSignalEnemyNotice() = default;

bool BasicSignalEnemyNotice::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BasicSignalEnemyNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    mBasicSigOn = mActor->checkBasicSig();
}

void BasicSignalEnemyNotice::leave_() {
    ksys::act::ai::Action::leave_();
}

void BasicSignalEnemyNotice::loadParams_() {}

void BasicSignalEnemyNotice::calc_() {
    ksys::act::ai::Action::calc_();

    if (mActor->checkBasicSig()) {
        if (!mBasicSigOn) {
            onBasicSigOn();
            mBasicSigOn = true;
        }
        calcBasicSigOn();
    } else {
        if (mBasicSigOn) {
            onBasicSigOff();
            mBasicSigOn = false;
        }
        calcBasicSigOff();
    }
}

}  // namespace uking::action
