#include "Game/Actor/Action/actionWarpOwnedHorse.h"

#include "Game/Actor/Horse/actHorseMgr.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

WarpOwnedHorse::WarpOwnedHorse(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpOwnedHorse::~WarpOwnedHorse() = default;

// NON_MATCHING: the warp message type temporary is placed in a different stack slot; the rest is
// identical.
bool WarpOwnedHorse::oneShot_() {
    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return false;

    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return false;

    auto* obj = link_data->findObjectByName("HorsePlacmentAnchor");
    if (!obj)
        return false;

    if (auto* horse_mgr = act::HorseMgr::instance()) {
        auto& horse_link = horse_mgr->getOwnedHorseLink();
        ksys::act::ActorLinkConstDataAccess accessor;
        if (horse_link.hasProc() && ksys::act::acquireActor(&horse_link, &accessor)) {
            const sead::Vector3f rotate = obj->getRotate();
            const sead::Vector3f translate = obj->getTranslate();
            mMtx.makeSRT(sead::Vector3f::ones, rotate, translate);
            mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                     ksys::MessageType(0x03800015), &mMtx, true);
            return true;
        }
    }

    return false;
}

void WarpOwnedHorse::loadParams_() {}

}  // namespace uking::action
