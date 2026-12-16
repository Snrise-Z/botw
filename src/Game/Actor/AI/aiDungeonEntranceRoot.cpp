#include "Game/Actor/AI/aiDungeonEntranceRoot.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::ai {

DungeonEntranceRoot::DungeonEntranceRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

DungeonEntranceRoot::~DungeonEntranceRoot() = default;

bool DungeonEntranceRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void DungeonEntranceRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;

    if (auto* map_object = actor->getMapObject()) {
        if (auto* lod = map_object->findPlacementLODLinkObject(nullptr)) {
            if (lod->getActorData().mFlags.isOnBit(ksys::map::ActorData::Flag::RevivalForUsed) &&
                !lod->checkRevivalFlag(ksys::map::ActorData::Flag::RevivalForUsed)) {
                actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
            }
        }
    }

    if (*mIsCheckClear_s) {
        sead::Vector3f pos;
        actor->getMtx().getTranslation(pos);
        sead::SafeString name;
        if (uking::ui::findDungeonNameForPositionImpl(name, pos, 5.0f)) {
            if (ksys::gdt::isDungeonCleared(name)) {
                changeChild("クリア");
            } else if (actor->checkBasicSig()) {
                changeChild("オープン");
            } else {
                changeChild("クローズ");
            }
        }
    } else if (actor->checkBasicSig()) {
        changeChild("オープン");
    } else {
        changeChild("クローズ");
    }

    if (auto* body = actor->findPhysicsBodyByName(ksys::act::getStr_EntitySensor().cstr(),
                                                  "EntitySensorBody"))
        body->addToWorld();
}

void DungeonEntranceRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void DungeonEntranceRoot::calc_() {
    auto* actor = mActor;
    if (isCurrentChild("クローズ") && actor->checkBasicSig())
        changeChild("オープン");
}

void DungeonEntranceRoot::loadParams_() {
    getStaticParam(&mIsCheckClear_s, "IsCheckClear");
}

}  // namespace uking::ai
