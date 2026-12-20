#include "Game/Actor/AI/aiInvisibleKorokRailMove.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

InvisibleKorokRailMove::InvisibleKorokRailMove(const InitArg& arg) : KorokRailMove(arg) {}

InvisibleKorokRailMove::~InvisibleKorokRailMove() = default;

bool InvisibleKorokRailMove::init_(sead::Heap* heap) {
    return KorokRailMove::init_(heap);
}

void InvisibleKorokRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    KorokRailMove::enter_(params);
    ksys::xlink::xlinkSearchAndEmit(mActor, "InvisibleMove_Sign", ksys::xlink::SearchType::Both,
                                    &mSignEffect);
}

void InvisibleKorokRailMove::calc_() {
    KorokRailMove::calc_();
    mSignEffect.setPos(mActor->getMtx().getTranslation());
}

void InvisibleKorokRailMove::calcOffsetFromPos(sead::Vector3f* offset, sead::Vector3f* pos) {
    pos->y = mActor->getMtx().getTranslation().y;

    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    offset->x = actor_pos.x - pos->x;
    offset->y = actor_pos.y - pos->y;
    offset->z = actor_pos.z - pos->z;
}

void InvisibleKorokRailMove::leave_() {
    KorokRailMove::leave_();
    mSignEffect.fadeXLink();
}

void InvisibleKorokRailMove::loadParams_() {
    KorokRailMove::loadParams_();
}

}  // namespace uking::ai
