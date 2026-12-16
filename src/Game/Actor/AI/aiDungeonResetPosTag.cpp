#include "Game/Actor/AI/aiDungeonResetPosTag.h"

#include <math/seadMathCalcCommon.h>
#include "Game/PlayerResetPosMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

DungeonResetPosTag::DungeonResetPosTag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonResetPosTag::~DungeonResetPosTag() = default;

bool DungeonResetPosTag::init_(sead::Heap* heap) {
    auto* actor = mActor;

    // Only actors linked by a "basic sig" object can register a reset position.
    if (actor->hasPlacementLinkForBasicSig())
        return true;

    sead::Vector3f pos;
    actor->getMtx().getTranslation(pos);

    f32 angle = 0.0f;
    auto* map_object = actor->getMapObject();
    if (map_object)
        angle = sead::Mathf::rad2deg(map_object->getRotate().y);

    PlayerResetPosMgr::instance()->addResetPos(pos, angle);
    return true;
}

void DungeonResetPosTag::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("待機");
}

void DungeonResetPosTag::calc_() {
    auto* actor = mActor;

    if (!actor->hasPlacementLinkForBasicSig())
        return;

    if (actor->checkBasicSig()) {
        if (isCurrentChild("待機"))
            changeChild("復帰位置指定");
    } else {
        if (!isCurrentChild("待機"))
            changeChild("待機");
    }
}

void DungeonResetPosTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonResetPosTag::loadParams_() {}

}  // namespace uking::ai
