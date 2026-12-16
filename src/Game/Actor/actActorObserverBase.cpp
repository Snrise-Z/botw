#include "Game/Actor/actActorObserverBase.h"
#include "Game/Actor/Area/actAreaActor.h"

#include <math/seadVector.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Utils/Debug.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::act {

ActorObserverBase::ActorObserverBase(ksys::act::ai::ActionBase* owner) : mOwner(owner) {}

void ActorObserverBase::preObserve() {}

void ActorObserverBase::postObserve() {}

const sead::Buffer<ObserverContactLayer>* ActorObserverBase::getContactLayers() const {
    return nullptr;
}

bool ActorObserverBase::observeCollisionBody(const CollisionBodyIterator& body) {
    return false;
}

bool ActorObserverBase::observeContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) {
    return false;
}

bool ActorObserverBase::isValidCollisionBody(const CollisionBodyIterator& body) {
    return true;
}

bool ActorObserverBase::isValidContactPoint(const ksys::phys::ContactPointInfo::Iterator& point) {
    return true;
}

bool ActorObserverBase::isCollisionBodyActorInCollisionRange(const CollisionBodyIterator& body,
                                                             const CollisionBodyIterator& begin,
                                                             const CollisionBodyIterator& end) {
    return false;
}

bool ActorObserverBase::isCollisionBodyActorInContactRange(
    const CollisionBodyIterator& body, const ksys::phys::ContactPointInfo::Iterator& begin,
    const ksys::phys::ContactPointInfo::Iterator& end) {
    return false;
}

bool ActorObserverBase::isContactPointActorInContactRange(
    const ksys::phys::ContactPointInfo::Iterator& point,
    const ksys::phys::ContactPointInfo::Iterator& begin,
    const ksys::phys::ContactPointInfo::Iterator& end) {
    return false;
}

bool ActorObserverBase::isContactPointActorInCollisionRange(
    const ksys::phys::ContactPointInfo::Iterator& point, const CollisionBodyIterator& begin,
    const CollisionBodyIterator& end) {
    return false;
}

// NON_MATCHING: the loop's exit paths are emitted as extra status checks instead of branching
// straight to the return; the logic is identical.
s32 ActorObserverBase::getAreaCol(ksys::act::ActorLinkConstDataAccess* accessor,
                                  s32 prev_area_col) {
    if (!accessor)
        return -1;

    auto* actor = mOwner ? mOwner->getActor() : nullptr;
    if (!actor)
        return -1;

    auto* object = actor->getMapObject();
    if (!object)
        return -1;

    auto* link_data = object->getLinkData();
    if (!link_data)
        return -1;

    const auto& links = link_data->mLinksOther.links;
    for (s32 i = prev_area_col < 0 ? 0 : prev_area_col + 1; i < links.size(); ++i) {
        const auto& link = links[i];
        if (link.type != ksys::map::MapLinkDefType::AreaCol)
            continue;
        if (!link.other_obj)
            continue;

        link.other_obj->getActorWithAccessor(*accessor);
        if (accessor->isDerivedFrom<AreaActor>())
            return i;
        accessor->acquire(nullptr);
    }

    return -1;
}

// NON_MATCHING: the virtual call target is loaded after the iterator rather than before and the
// iterator is materialised at a slightly different point; instruction scheduling only.
bool ActorObserverBase::shouldSkipCollisionBodyForPreviousAreas(const CollisionBodyIterator& body,
                                                                s32 prev_area_col) {
    ksys::act::ActorLinkConstDataAccess accessor;

    for (s32 area_col = getAreaCol(&accessor, -1); area_col >= 0;
         area_col = getAreaCol(&accessor, area_col)) {
        if (area_col >= prev_area_col)
            break;

        if (!accessor.hasProc() || accessor.isDeletedOrDeleting())
            continue;

        if (auto* info = AreaActor::getCollisionInfoMaybe(accessor)) {
            CollisionBodyIterator begin{info, info->getCollidingBodies().front()};

            if (isCollisionBodyActorInCollisionRange(body, begin,
                                                     CollisionBodyIterator{nullptr, nullptr}))
                return true;
        }

        if (auto* points = AreaActor::getContactPointInfoMaybe(accessor)) {
            if (isCollisionBodyActorInContactRange(body, points->begin(), points->end()))
                return true;
        }
    }

    return false;
}

// NON_MATCHING: the virtual call target is loaded after the iterator rather than before, and the
// iterators are materialised at slightly different points; instruction scheduling only.
bool ActorObserverBase::shouldSkipContactPointForPreviousAreas(
    const ksys::phys::ContactPointInfo::Iterator& point, s32 prev_area_col) {
    ksys::act::ActorLinkConstDataAccess accessor;

    for (s32 area_col = getAreaCol(&accessor, -1); area_col >= 0;
         area_col = getAreaCol(&accessor, area_col)) {
        if (area_col >= prev_area_col)
            break;

        if (!accessor.hasProc() || accessor.isDeletedOrDeleting())
            continue;

        if (auto* info = AreaActor::getCollisionInfoMaybe(accessor)) {
            CollisionBodyIterator begin{info, info->getCollidingBodies().front()};

            if (isContactPointActorInCollisionRange(point, begin,
                                                    CollisionBodyIterator{nullptr, nullptr}))
                return true;
        }

        if (auto* points = AreaActor::getContactPointInfoMaybe(accessor)) {
            if (isContactPointActorInContactRange(point, points->begin(), points->end()))
                return true;
        }
    }

    return false;
}

// NON_MATCHING: the stack slots for the accessor and the message type are swapped, shifting all
// their offsets; the logic and instruction sequence are otherwise identical.
void ActorObserverBase::sendContactLayers() {
    static constexpr u32 cContactLayersMessage = 0x04800001;

    if (mContactLayersSent && !mShouldResendContactLayers)
        return;

    if (!mOwner)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;

    for (s32 area_col = getAreaCol(&accessor, -1); area_col >= 0;
         area_col = getAreaCol(&accessor, area_col)) {
        if (!accessor.hasProc())
            continue;

        const auto* layers = getContactLayers();
        if (!layers)
            continue;

        const auto* id = accessor.getMessageTransceiverId();
        for (const auto& layer : *layers)
            mOwner->sendMessage(*id, ksys::MessageType(cContactLayersMessage),
                                const_cast<ObserverContactLayer*>(&layer));
    }

    mContactLayersSent = 1;
    mShouldResendContactLayers = 0;
}

void ActorObserverBase::enterAndResetContactLayersSent() {
    reportMissingAreaColLink();
    mContactLayersSent = 0;
}

// NON_MATCHING: the stack frame is 16 bytes smaller and registers are allocated differently; the
// logic is identical.
void ActorObserverBase::reportMissingAreaColLink() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (getAreaCol(&accessor, -1) >= 0)
        return;

    auto* actor = mOwner ? mOwner->getActor() : nullptr;
    if (!actor)
        return;

    sead::FixedSafeString<64> placement_name;
    sead::FixedSafeString<64> unique_name;
    actor->getPlacementNameAndUniqueName(&placement_name, &unique_name);

    const sead::Vector3f pos = actor->getMtx().getTranslation();
    sead::FormatFixedSafeString<128> message("このアクタの座標(%f,%f,%f)", pos.x, pos.y, pos.z);
    ksys::util::PrintDebug(message);
}

bool ActorObserverBase::handleMessage(const ksys::Message* message) {
    static constexpr u32 cContactLayerMessage = 0x04800002;

    if (!message)
        return true;

    if (message->getType().value != cContactLayerMessage)
        return false;

    mShouldResendContactLayers = 1;
    return true;
}

// NON_MATCHING: the area loop's exits are emitted as a state machine with extra status checks and
// the stack slots of the iterators differ; the logic is identical.
void ActorObserverBase::observe() {
    ksys::act::ActorLinkConstDataAccess accessor;

    for (s32 area_col = getAreaCol(&accessor, -1); area_col >= 0;
         area_col = getAreaCol(&accessor, area_col)) {
        if (!accessor.hasProc() || accessor.isDeletedOrDeleting())
            continue;

        auto* info = AreaActor::getCollisionInfoMaybe(accessor);
        bool observed = false;

        if (info) {
            CollisionBodyIterator begin{info, info->getCollidingBodies().front()};
            CollisionBodyIterator it = begin;

            while (it.body) {
                if (isValidCollisionBody(it) &&
                    !isCollisionBodyActorInCollisionRange(it, begin, it) &&
                    !shouldSkipCollisionBodyForPreviousAreas(it, area_col) &&
                    observeCollisionBody(it)) {
                    observed = true;
                    break;
                }
                it.body = info->getCollidingBodies().next(it.body);
            }
        }

        if (observed)
            break;

        auto* points = AreaActor::getContactPointInfoMaybe(accessor);
        if (!points)
            continue;

        if (info) {
            CollisionBodyIterator begin{info, info->getCollidingBodies().front()};
            CollisionBodyIterator end{nullptr, nullptr};
            auto point_begin = points->begin();
            auto point_end = points->end();

            for (auto it = point_begin; it != point_end; ++it) {
                if (!isValidContactPoint(it))
                    continue;
                if (isContactPointActorInCollisionRange(it, begin, end))
                    continue;
                if (isContactPointActorInContactRange(it, point_begin, it))
                    continue;
                if (shouldSkipContactPointForPreviousAreas(it, area_col))
                    continue;
                if (observeContactPoint(it))
                    return;
            }
        } else {
            auto point_begin = points->begin();
            auto point_end = points->end();

            for (auto it = point_begin; it != point_end; ++it) {
                if (!isValidContactPoint(it))
                    continue;
                if (isContactPointActorInContactRange(it, point_begin, it))
                    continue;
                if (shouldSkipContactPointForPreviousAreas(it, area_col))
                    continue;
                if (observeContactPoint(it))
                    return;
            }
        }
    }
}

}  // namespace uking::act
