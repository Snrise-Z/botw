#include "Game/Actor/Action/actionDgnObjDlcGondolaCreateTag.h"

#include <prim/seadSafeString.h>
#include "Game/Actor/AI/aiMoveAndFreeFallGondola.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/StasisMgrSecondaryBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorSystem.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/System/VFR.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::action {

namespace {

/// The stasis messages that StasisMgr sends to an actor whose stasis state changed (see
/// StasisMgr::toggleStasisOnActor). The tag forwards them to every gondola it manages.
// TODO: give these message types proper names once their receivers are decompiled.
constexpr u32 cStasisOnMessageType = 0x03000003;
constexpr u32 cStasisOffMessageType = 0x03000004;

}  // namespace

// The receiver's destructor is defined in this translation unit (rather than in the receiver's own
// files, which only hold its inline definitions) so that the create tag's destructor and message
// handler can inline it, which is what the original does.
MessageReceiverBroadCastUnregister::~MessageReceiverBroadCastUnregister() = default;

// NON_MATCHING: codegen only. The address of the second link pool's pointer array is derived from
// the object itself instead of from the slot storage pointer the original already holds; every
// member is initialised with the same value.
DgnObjDlcGondolaCreateTag::DgnObjDlcGondolaCreateTag(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

// NON_MATCHING: codegen only. The address of the first proc handle is computed one destructor call
// earlier than in the original; the members are destroyed in the same order and the same calls are
// made.
DgnObjDlcGondolaCreateTag::~DgnObjDlcGondolaCreateTag() = default;

bool DgnObjDlcGondolaCreateTag::init_(sead::Heap* heap) {
    acquireReferenceLinks();

    for (s32 i = 0; i < cNumGondolas; ++i)
        requestCreateGondola(&mGondolaHandles[i], *mIntervalTime_m * static_cast<f32>(i + 1));

    return true;
}

void DgnObjDlcGondolaCreateTag::enter_(ksys::act::ai::InlineParamPack* params) {
    acquireReferenceLinks();
    requestCreateGondola(&mGondolaHandles[cNumGondolas], 0.0f);
    mIntervalTimer = *mIntervalTime_m;
}

void DgnObjDlcGondolaCreateTag::leave_() {
    for (auto& handle : mGondolaHandles)
        handle.deleteProc();
}

void DgnObjDlcGondolaCreateTag::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
    getMapUnitParam(&mIntervalTime_m, "IntervalTime");
    getMapUnitParam(&mRailMoveSpeed_m, "RailMoveSpeed");
}

void DgnObjDlcGondolaCreateTag::calc_() {
    for (s32 i = 0; i < cNumGondolas; ++i) {
        if (mGondolaHandles[i].isAllocatedOrFailed())
            registerCreatedGondola(&mGondolaHandles[i]);
    }

    mIntervalTimer += ksys::VFR::instance()->getRawDeltaTime();
    if (mIntervalTimer > *mIntervalTime_m) {
        auto& handle = mGondolaHandles[cNumGondolas];
        registerCreatedGondola(&handle);
        if (!handle.isAllocatedOrFailed()) {
            requestCreateGondola(&handle, 0.0f);
            mIntervalTimer = 0.0f;
        }
    }

    // Forget the gondolas that no longer exist.
    if (mCreatedGondolaLinks.size() != 0) {
        u32 i = 0;
        do {
            if (!mCreatedGondolaLinks[i]->hasProc()) {
                mCreatedGondolaLinks.release(i, 1);
                i = 0;
            } else {
                ++i;
            }
        } while (i < mCreatedGondolaLinks.size());
    }
}

// NON_MATCHING: codegen only. The compiler carries an already incremented copy of the loop counter
// around and schedules the initialisation of the actor accessor before the branch that collects the
// link, which is where the two versions differ.
bool DgnObjDlcGondolaCreateTag::handleMessage_(const ksys::Message& message) {
    if (mReceiver.receive(message)) {
        // A gondola unregistered itself: drop the link to it.
        if (mCreatedGondolaLinks.size() != 0) {
            u32 i = 0;
            do {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(mCreatedGondolaLinks[i], &accessor);
                if (accessor.hasProc()) {
                    const auto* dest = accessor.getMessageTransceiverId();
                    const auto& source = message.getSource();
                    if (dest->queue_id == source.queue_id && dest->id == source.id) {
                        mCreatedGondolaLinks.release(i, 1);
                        break;
                    }
                }
                ++i;
            } while (i < mCreatedGondolaLinks.size());
        }
        return false;
    }

    const u32 type = message.getType().value;
    if (type != cStasisOnMessageType && type != cStasisOffMessageType)
        return false;

    // Forward the message to every gondola except the one that sent it.
    if (mReferencingGondolaLinks.size() != 0) {
        u32 i = 0;
        do {
            forwardMessageToGondola(mReferencingGondolaLinks[i], message);
            ++i;
        } while (i < mReferencingGondolaLinks.size());
    }

    if (mCreatedGondolaLinks.size() != 0) {
        u32 i = 0;
        do {
            forwardMessageToGondola(mCreatedGondolaLinks[i], message);
            ++i;
        } while (i < mCreatedGondolaLinks.size());
    }

    return false;
}

// NON_MATCHING: codegen only. The compiler reuses the address it has already computed for the link
// that it looks at instead of computing it a second time, and assigns other registers to the loop
// counters; the filtered links, the allocations and the acquisitions are identical.
void DgnObjDlcGondolaCreateTag::acquireReferenceLinks() {
    auto* map_object = mActor->getMapObject();
    if (!map_object)
        return;
    auto* link_data = map_object->getLinkData();
    if (!link_data)
        return;

    const auto& links = link_data->mLinksToSelf.links;
    for (u32 i = 0; i < links.size(); ++i) {
        const auto& link = links[i];
        if (link.type != ksys::map::MapLinkDefType::Reference || !link.other_obj)
            continue;

        auto* proc_link = mReferencingGondolaLinks.alloc();
        if (!proc_link)
            return;

        mReferencingGondolaLinks.mLinks.pushBack(proc_link);
        proc_link->acquire(link.other_obj->tryGetActor(false), false);
    }
}

// NON_MATCHING: codegen only. The heap accessor BaseProcHeapMgr::getHeap() is not inlined in this
// build because its definition lives in another translation unit, so the heap pointer is fetched
// through a call, and the creation parameters are stored in a different order; the requested actor,
// its parameters and the handle are identical.
void DgnObjDlcGondolaCreateTag::requestCreateGondola(ksys::act::BaseProcHandle* handle,
                                                     f32 offset_time) {
    if (mCreatedGondolaLinks.isFull())
        return;
    if (handle->isAllocatedOrFailed())
        return;

    uking::act::ActorInstParams params;
    params->addPosition(mActor->getMtx().getTranslation());
    params->add(*mRailMoveSpeed_m, "RailMoveSpeed");
    params->add(offset_time, "GondolaRailOffsetTime");

    ksys::act::ActorCreator::instance()->requestCreateActor(
        mActorName_s.cstr(), ksys::act::BaseProcHeapMgr::instance()->getHeap(), handle, &params,
        nullptr, 1);
}

// NON_MATCHING: codegen only. The capacity tests of the link array are compiled with the branches
// laid out the other way round and the loop counters are assigned differently; the released proc,
// the registered link and the AI setup are identical.
void DgnObjDlcGondolaCreateTag::registerCreatedGondola(ksys::act::BaseProcHandle* handle) {
    if (!handle->isProcReady()) {
        auto& last_handle = mGondolaHandles[cNumGondolas];
        if (last_handle.hasProcCreationFailed())
            last_handle.deleteProcIfFailed();
        return;
    }

    auto* proc = handle->releaseAndWakeProc();
    if (!proc)
        return;
    auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
    if (!actor)
        return;

    // The original does not check the result of alloc(); the pool has far more slots than the tag
    // can ever hold gondolas, so the pool is never full here.
    auto* link = mCreatedGondolaLinks.alloc();
    mCreatedGondolaLinks.mLinks.pushBack(link);
    link->acquire(proc, false);

    auto* rail = mActor->getRail(0);
    auto* gondola_ai = findDescendantOfTypeRecursive(actor->getRootAi());
    if (!gondola_ai)
        return;

    gondola_ai->setCreateTagLink(mActor);
    gondola_ai->setRailAndOffsetTime(rail);
}

void DgnObjDlcGondolaCreateTag::forwardMessageToGondola(ksys::act::BaseProcLink* link,
                                                        const ksys::Message& message) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (!accessor.hasProc())
        return;

    const auto& source = message.getSource();
    const auto* dest = accessor.getMessageTransceiverId();
    if (!source.isRegistered() || !dest->isRegistered())
        return;
    if (source.queue_id == dest->queue_id && source.id == dest->id)
        return;

    ksys::act::ActorSystem::instance()->getStasisMgr()->sendMessageToActor(
        sead::DynamicCast<ksys::act::Actor>(link->getProc(nullptr, nullptr)),
        static_cast<s32>(message.getType().value), true);
}

uking::ai::MoveAndFreeFallGondola*
DgnObjDlcGondolaCreateTag::findDescendantOfTypeRecursive(ksys::act::ai::ActionBase* action) {
    if (action->getNumChildren() != 0) {
        u32 i = 0;
        do {
            auto* descendant = findDescendantOfTypeRecursive(action->getChild(i));
            if (descendant)
                return descendant;
            ++i;
        } while (i < action->getNumChildren());
    }

    return sead::DynamicCast<uking::ai::MoveAndFreeFallGondola>(action);
}

}  // namespace uking::action
