#include "Game/Actor/Horse/actHorseBase.h"

namespace uking::act {

HorseReins* HorseBase::getManeGrabbedActor() {
    return sead::DynamicCast<HorseReins>(mManeGrabbedLink.getProc(nullptr, nullptr));
}

HorseReins* HorseBase::getReinsActor() {
    return sead::DynamicCast<HorseReins>(mReinsLink.getProc(nullptr, nullptr));
}

HorseReins* HorseBase::getReinsActorConst() const {
    return sead::DynamicCast<HorseReins>(mReinsLink.getProc(nullptr));
}

HorseReins* HorseBase::getSaddleActor() {
    return sead::DynamicCast<HorseReins>(mSaddleLink.getProc(nullptr, nullptr));
}

HorseReins* HorseBase::getSaddleActorConst() const {
    return sead::DynamicCast<HorseReins>(mSaddleLink.getProc(nullptr));
}

}  // namespace uking::act
