#include "Game/Actor/Action/actionSetResetPos.h"

#include "Game/PlayerResetPosMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

SetResetPos::SetResetPos(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SetResetPos::~SetResetPos() = default;

bool SetResetPos::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SetResetPos::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);

    f32 angle = 0.0f;
    if (auto* map_obj = actor->getMapObject())
        angle = sead::Mathf::rad2deg(map_obj->getRotate().y);

    PlayerResetPosMgr::instance()->setResetPos(pos, actor, angle);
}

void SetResetPos::leave_() {
    auto* actor = mActor;
    PlayerResetPosMgr::instance()->clearResetPosIfOwner(actor);
}

void SetResetPos::loadParams_() {}

void SetResetPos::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
