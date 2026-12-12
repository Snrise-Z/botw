#include "Game/Actor/Area/Action/actionAreaOutRecreateActorAction.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

AreaOutRecreateActorAction::AreaOutRecreateActorAction(const InitArg& arg) : AreaActionBase(arg) {}

AreaOutRecreateActorAction::~AreaOutRecreateActorAction() {
    mContactLayers.freeBuffer();
}

// NON_MATCHING: the original keeps the default construction of the first contact layer (interleaved
// with the buffer pointer update) while ours removes it as a dead store after the layer is
// assigned; only the instruction schedule differs.
bool AreaOutRecreateActorAction::init_(sead::Heap* heap) {
    if (!mContactLayers.tryAllocBuffer(2, heap))
        return false;

    mContactLayers[0].layer = ksys::phys::ContactLayer::SensorObject;
    mContactLayers[1].layer = ksys::phys::ContactLayer::SensorSmallObject;
    return true;
}

void AreaOutRecreateActorAction::preObserve() {
    mNumObservedObjectIdxs = 0;
}

bool AreaOutRecreateActorAction::observeActor(ksys::act::ActorLinkConstDataAccess* accessor) {
    if (!mActor)
        return true;
    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return true;
    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return true;

    for (auto& link : link_data->mLinksOther.links) {
        if (link.type == ksys::map::MapLinkDefType::Recreate) {
            auto* other_obj = link.other_obj;
            if (other_obj && other_obj == accessor->getMapObject()) {
                mObservedObjectIdxs[mNumObservedObjectIdxs] = other_obj->getIdx();
                ++mNumObservedObjectIdxs;
                break;
            }
        }
    }

    return mNumObservedObjectIdxs >= mObservedObjectIdxs.size();
}

void AreaOutRecreateActorAction::postObserve() {
    auto* actor = mActor;
    if (!actor)
        return;
    auto* map_object = actor->getMapObject();
    if (!map_object)
        return;
    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return;

    auto& links = link_data->mLinksOther.links;
    for (auto& link : links) {
        if (link.type != ksys::map::MapLinkDefType::Recreate)
            continue;
        auto* other_obj = link.other_obj;
        if (!other_obj)
            continue;

        ksys::act::ActorLinkConstDataAccess accessor;
        other_obj->getActorWithAccessor(accessor);
        if (!accessor.hasProc() || !accessor.isStateCalc())
            continue;

        bool found = false;
        for (s32 j = 0; j < mNumObservedObjectIdxs; ++j) {
            if (mObservedObjectIdxs[j] == other_obj->getIdx()) {
                found = true;
                break;
            }
        }
        if (!found)
            actor->requestRecreateLinkedActor(&accessor);
    }
}

// The base class models the returned contact layer buffer as an integer handle (see
// ActorObserverBase).
// NON_MATCHING: because the handle is modelled as u32, clang returns it in a 32-bit register
// instead of a 64-bit one (the pointer value is unchanged); codegen-only.
u32 AreaOutRecreateActorAction::getContactLayers() const {
    return static_cast<u32>(reinterpret_cast<u64>(&mContactLayers));
}

}  // namespace uking::action
