#include "Game/Actor/Area/actArea.h"

#include "Game/Actor/actObserverContactLayer.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

Area::~Area() = default;

Area* Area::construct(const CreateArg& arg, sead::Heap* heap) {
    return new (heap, std::nothrow) Area(arg);
}

bool Area::handleActorMessage(const ksys::Message* message) {
    static constexpr u32 cContactLayersMessage = 0x04800001;

    if (!message)
        return true;

    if (message->getType().value != cContactLayersMessage)
        return false;

    auto* observer_layer = static_cast<ObserverContactLayer*>(message->getUserData());
    if (!observer_layer)
        return false;

    auto* body = getColBody();
    if (!body)
        return false;

    auto* collision_info = mCollisionInfo;
    if (!collision_info)
        return false;

    auto* contact_point_info = mContactPointInfo;
    if (!contact_point_info)
        return false;

    ksys::phys::receiverMaskEnableLayer(&mSensorCollisionMask, observer_layer->layer);
    body->setSensorCustomReceiver(mSensorCollisionMask);
    collision_info->enableLayer(observer_layer->layer);
    contact_point_info->enableLayer(observer_layer->layer);
    observer_layer->isEnabled = true;
    mContactLayersEnabled = 1;
    return true;
}

// NON_MATCHING: the message type temporary is materialised 4 bytes lower on the stack; the
// instruction sequence and logic are otherwise identical.
void Area::notifyAreaColLinkedActors() {
    static constexpr u32 cContactLayerMessage = 0x04800002;

    auto* object = getMapObject();
    if (!object)
        return;

    auto* link_data = object->getLinkData();
    if (!link_data)
        return;

    const auto& links = link_data->mLinksToSelf.links;
    for (const auto& link : links) {
        if (link.type != ksys::map::MapLinkDefType::AreaCol)
            continue;

        auto* other_obj = link.other_obj;
        if (!other_obj)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        other_obj->getActorWithAccessor(accessor);
        sendMessageMaybe(*accessor.getMessageTransceiverId(),
                         ksys::MessageType(cContactLayerMessage), nullptr, true);
    }
}

void Area::setUpColBody(ksys::phys::RigidBody* body) {
    AreaActor::setUpColBody(body);
    body->setSensorCustomReceiver(mSensorCollisionMask);
}

void Area::setUpContactLayers() {
    constexpr auto layer = ksys::phys::ContactLayer::SensorPlayer;

    if (mCollisionInfo)
        mCollisionInfo->enableLayer(layer);

    if (mContactPointInfo)
        mContactPointInfo->enableLayer(layer);
}

ksys::phys::ContactLayer Area::getContactLayer() const {
    return ksys::phys::ContactLayer::SensorCustomReceiver;
}

}  // namespace uking::act
