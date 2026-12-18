#include "KingSystem/Event/evtManager.h"

#include <basis/seadNew.h>
#include <container/seadListImpl.h>
#include <heap/seadHeap.h>
#include <new>
#include <prim/seadRuntimeTypeInfo.h>
#include <resource/seadResource.h>
#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Event/evtActionContext.h"
#include "KingSystem/Event/evtActor.h"
#include "KingSystem/Event/evtActorFactory.h"
#include "KingSystem/Event/evtBaseProcLinkForEvent.h"
#include "KingSystem/Event/evtContext.h"
#include "KingSystem/Event/evtEvent.h"
#include "KingSystem/Event/evtEventFlowMgr.h"
#include "KingSystem/Event/evtEventFlowchart.h"
#include "KingSystem/Event/evtEventMgrDebug.h"
#include "KingSystem/Event/evtEventMovie.h"
#include "KingSystem/Event/evtEventPatroller.h"
#include "KingSystem/Event/evtEventSysActors.h"
#include "KingSystem/Event/evtEventTimeline.h"
#include "KingSystem/Event/evtEventTimelineClipTable.h"
#include "KingSystem/Event/evtInfoData.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Resource/Event/resResourceDemo.h"
#include "KingSystem/Resource/Event/resResourceEventFlow.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resLoadRequest.h"
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/HeapUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace ksys::evt {

namespace {

// Flags used for event links that are updated every frame.
constexpr int cEachFrameFlags = 0x1f4;

}  // namespace

SEAD_SINGLETON_DISPOSER_IMPL(Manager)

// NON_MATCHING: the compiler coalesces the zero-initialisation of the contiguous pointer/integer
// members into fewer stores and orders the free-list setup, vector stores and fixed-string
// construction differently; the logic is identical.
Manager::Manager() : mTransceiver(*this) {
    mPendingEvents.setBuffer(0x100);

    _1d190.set(0.0f, 4.0f, -4.0f);
    _1d1a4.set(0.0f, 0.0f, 5.0f);

    for (Context*& context : mContexts)
        context = nullptr;
    mActiveContext = nullptr;
    mActiveContext2 = nullptr;

    _1d2e8 = nullptr;
    _1d2f0 = 0;
    mNoActiveEventFrameCount = 999;

    mFlags |= 2;
}

void Manager::patrolPreCalc() {
    if (mEventMgrDebug)
        ::evt::initDebugStuff(mEventMgrDebug);

    if (mPatroller)
        mPatroller->update();
}

void Manager::initBeforeStageGenB() {
    mResidentFlags &= ~2u;
}

bool Manager::stubbedRet0() const {
    return false;
}

void Manager::stubbed() {}

// NON_MATCHING: the compiler strength-reduces the list-clearing loop around the node pointer
// instead of the embedded link pointer, so the sentinel comparison and the surrounding loads are
// scheduled differently; the logic is identical.
void Manager::residentMgrFinish() {
    mResidentFlags |= 2;

    for (Context* context : mContexts) {
        if (context)
            context->startEventFlow(false);
    }

    mEventFlowMgr->unloadAll(false);

    mSceneChangeEventFlows[0] = nullptr;
    mSceneChangeEventFlows[1] = nullptr;

    mPendingEventsLock.lock();
    mPendingEvents.clear();
    mPendingEventsLock.unlock();
}

// NON_MATCHING: the compiler assigns the local strings and the two parsed string pointers to
// different stack slots than the original; the instruction sequence is equivalent.
void getActiveEventFlowPath(act::Actor* actor, sead::BufferedSafeString* flow_path) {
    if (!flow_path)
        return;

    sead::FixedSafeString<128> event_name;
    sead::FixedSafeString<128> entry_point;

    Manager* manager = Manager::instance();
    if (manager) {
        const char* name = nullptr;
        const char* entry = nullptr;
        if (manager->getActiveEventName(&name, &entry, actor)) {
            event_name.copy(name);
            entry_point.copy(entry);
        }
    }

    if (event_name.isEmpty())
        return;

    flow_path->copy("EventFlow/");
    flow_path->appendWithFormat("%s", event_name.cstr());

    if (entry_point.isEmpty())
        flow_path->append(".bfevtm");
    else
        flow_path->append(".bfevfl");
}

Event* makeEventFlowByName(Event* event, sead::Heap* heap, const sead::SafeString& flow_name,
                           const sead::SafeString& entry_point, const Event::InitArg& arg) {
    al::ByamlIter iter;

    if (InfoData::instance()->getEntry(&iter, flow_name, entry_point))
        return makeEventFlow(event, heap, &iter, arg);

    return makeEventFlow(event, heap, nullptr, arg);
}

// NON_MATCHING: the compiler allocates the locals at different stack slots and assigns different
// registers to the temporaries than the original; the instruction sequence is equivalent.
Event* makeEventFlow(Event*, sead::Heap* heap, const al::ByamlIter* iter,
                     const Event::InitArg& arg) {
    Event::InitArg args = arg;

    bool is_timeline = false;
    bool is_timeline_found = false;
    const char* mode = "Seamless";
    const char* next_event = nullptr;
    const char* movie = nullptr;
    bool always_movie = true;
    bool text_only_movie = false;
    bool exist_fade_in = true;
    bool exist_flag_control = false;
    bool auto_save = false;
    bool exist_gimmick_reset = false;
    bool exist_enable_camera_input = false;
    bool exist_disable_camera_input = false;
    bool is_pause_non_demo_member = true;
    bool is_hide_non_demo_member = false;
    bool is_hide_non_demo_member_charactor = false;
    s32 fade_in_color = 1;
    s32 fade_out_color = 1;
    bool exist_disable_unequip_in_event = false;
    bool exist_disable_unlift_in_event = false;
    bool exist_enable_squat_in_event = false;
    bool exist_disable_getoff_sunaz_in_event = false;
    bool disable_event_start_interval = false;
    bool demo_event = false;
    s32 wait_frame = 0;
    bool vanish_motorcycle = false;
    bool cloth_centererd_at_location = false;

    bool use_movie = false;
    bool has_movie = false;
    bool not_found_movie = false;

    args.mHasCameraData = false;

    if (iter) {
        is_timeline_found = iter->tryGetBoolByKey(&is_timeline, "is_timeline");
        iter->tryGetStringByKey(&mode, "mode");

        if (!(Manager::instance()->getFlags() & 0x4))
            iter->tryGetStringByKey(&next_event, "next_event");

        if (iter->tryGetStringByKey(&movie, "movie")) {
            always_movie = true;
            iter->tryGetBoolByKey(&always_movie, "always_movie");
            if (!always_movie) {
                if (Manager::instance()->getFlags() & 0x2)
                    use_movie = true;
                else
                    movie = nullptr;
            }
            has_movie = true;
        }

        bool found_not_found_movie = false;
        if (iter->tryGetBoolByKey(&found_not_found_movie, "not_found_movie")) {
            if (Manager::instance()->getFlags() & 0x2)
                use_movie = true;
            not_found_movie = true;
        }

        iter->tryGetBoolByKey(&text_only_movie, "text_only_movie");
        iter->tryGetBoolByKey(&exist_fade_in, "exist_fade_in");
        iter->tryGetBoolByKey(&exist_flag_control, "exist_flag_control");
        iter->tryGetBoolByKey(&auto_save, "auto_save");
        iter->tryGetBoolByKey(&exist_gimmick_reset, "exist_gimmick_reset");
        iter->tryGetBoolByKey(&exist_enable_camera_input, "exist_enable_camera_input");
        iter->tryGetBoolByKey(&exist_disable_camera_input, "exist_disable_camera_input");
        iter->tryGetBoolByKey(&is_pause_non_demo_member, "is_pause_non_demo_member");
        iter->tryGetBoolByKey(&is_hide_non_demo_member, "is_hide_non_demo_member");
        iter->tryGetBoolByKey(&is_hide_non_demo_member_charactor,
                              "is_hide_non_demo_member_charactor");
        iter->tryGetIntByKey(&fade_in_color, "fade_in_color");
        iter->tryGetIntByKey(&fade_out_color, "fade_out_color");
        iter->tryGetBoolByKey(&exist_disable_unequip_in_event, "exist_disable_unequip_in_event");
        iter->tryGetBoolByKey(&exist_disable_unlift_in_event, "exist_disable_unlift_in_event");
        iter->tryGetBoolByKey(&exist_enable_squat_in_event, "exist_enable_squat_in_event");
        iter->tryGetBoolByKey(&exist_disable_getoff_sunaz_in_event,
                              "exist_disable_getoff_sunaz_in_event");
        iter->tryGetBoolByKey(&disable_event_start_interval, "disable_event_start_interval");
        iter->tryGetBoolByKey(&demo_event, "demo_event");

        args.mLastCameraFov = 0.0f;
        args.mInitCameraFov = 0.0f;
        args.mSpecialActorName = nullptr;

        if (al::tryGetByamlV3f(&args.mInitCameraPos, *iter, "init_camera_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mInitCameraAt, *iter, "init_camera_at"))
            args.mHasCameraData = true;
        if (al::tryGetByamlF32(&args.mInitCameraFov, *iter, "init_camera_fov"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastCameraPos, *iter, "last_camera_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastCameraAt, *iter, "last_camera_at"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastPlayerPos, *iter, "last_player_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastPlayerDir, *iter, "last_player_dir"))
            args.mHasCameraData = true;
        if (al::tryGetByamlF32(&args.mLastCameraFov, *iter, "last_camera_fov"))
            args.mHasCameraData = true;
        iter->tryGetStringByKey(&args.mSpecialActorName, "special_actor_name");
        if (al::tryGetByamlV3f(&args.mLastSpecialActorPos, *iter, "last_special_actor_pos"))
            args.mHasCameraData = true;
        if (al::tryGetByamlV3f(&args.mLastSpecialActorDir, *iter, "last_special_actor_dir"))
            args.mHasCameraData = true;

        iter->tryGetIntByKey(&wait_frame, "wait_frame");
        iter->tryGetBoolByKey(&vanish_motorcycle, "vanish_motorcycle");
        iter->tryGetBoolByKey(&cloth_centererd_at_location, "cloth_centererd_at_location");
    }

    args.mAsync = false;
    const sead::SafeString mode_str{mode};
    if (mode_str == "FullPackage")
        args.mMode = 0;
    else if (mode_str == "Seamless")
        args.mMode = 2;
    else if (mode_str == "Load")
        args.mMode = 1;
    else if (mode_str == "Async") {
        args.mMode = 3;
        args.mAsync = true;
    }

    if (args.mModeOverride != 4 && !demo_event)
        args.mMode = args.mModeOverride;

    args.mTextOnlyMovie = text_only_movie;
    args.mExistFadeIn = exist_fade_in;
    args.mExistFlagControl = exist_flag_control;
    args.mAutoSave = auto_save;
    args.mExistGimmickReset = exist_gimmick_reset;
    args.mExistEnableCameraInput = exist_enable_camera_input;
    args.mExistDisableCameraInput = exist_disable_camera_input;
    args.mIsPauseNonDemoMember = is_pause_non_demo_member;
    args.mIsHideNonDemoMember = is_hide_non_demo_member;
    args.mIsHideNonDemoMemberCharactor = is_hide_non_demo_member_charactor;
    args.mFadeInColor = static_cast<u8>(fade_in_color);
    args.mDemoEvent = demo_event;
    args.mWaitFrame = wait_frame;
    args.mDisableEventStartInterval = disable_event_start_interval;
    args.mVanishMotorcycle = vanish_motorcycle;
    args.mClothCenteredAtLocation = cloth_centererd_at_location;
    args.mMovie = movie;
    args.mHasMovie = has_movie;
    args.mFadeOutColor = static_cast<u8>(fade_out_color);
    args.mExistDisableUnequipInEvent = exist_disable_unequip_in_event;
    args.mExistDisableUnliftInEvent = exist_disable_unlift_in_event;
    args.mExistDisableGetoffSunazInEvent = exist_disable_getoff_sunaz_in_event;
    args.mUseMovie = use_movie;
    args.mNotFoundMovie = not_found_movie;
    args.mExistEnableSquatInEvent = exist_enable_squat_in_event;
    args.mIter = iter;
    args.mNextEvent = next_event;

    if (!text_only_movie && !movie) {
        if (is_timeline_found && is_timeline)
            return new (heap, 8) EventTimeline(args);
        return new (heap, 8) EventFlowchart(args);
    }

    return new (heap, 8) EventMovie(args);
}

// NON_MATCHING: the debug-heap fallback is emitted as a call to util::getCurrentHeap() instead
// of the inlined field access the original uses, and two locals are assigned to different
// registers; the logic is identical.
void Manager::init(sead::Heap* heap, sead::Heap* debug_heap) {
    mEventHeap = util::DualHeap::tryCreate(0x300000, sead::SafeString("EventHeap"), heap,
                                           util::getDebugHeap() ? util::getDebugHeap() :
                                                                  util::getCurrentHeap(),
                                           8, sead::Heap::cHeapDirection_Forward, true);
    if (!mEventHeap)
        return;

    if (debug_heap) {
        mEventMgrDebug = new (debug_heap, 8) EventMgrDebug();
        mPatroller = new (debug_heap, 8) EventPatroller();
    }

    res::Demo::registerFactory(mEventHeap);
    res::EventFlowchart::registerFactory(mEventHeap);
    res::EventTimeline::registerFactory(mEventHeap);

    mEventTimelineClipTable = new (mEventHeap, 8) EventTimelineClipTable();

    mActionContexts = new (mEventHeap, 8) ActionContext[0x100];
    for (s32 i = 0; i < 0x100; ++i)
        mActionContexts[i].reset();

    mEventFlowMgr = new (mEventHeap, 8) EventFlowMgr(mEventHeap);

    auto* actor_states = new (mEventHeap, 8) ActorEventState[0xc8];
    _1d2e8 = actor_states;

    mEventSysActors = new (mEventHeap, 8) EventSysActors();
}

void Manager::initBeforeStageGen() {
    mNoActiveEventFrameCount = 999;
}

void Manager::setFlags1000() {
    mFlags |= 0x1000;
}

bool Manager::hasActiveEvent() const {
    return mActiveContext != nullptr;
}

Event* Manager::getActiveEvent() const {
    Context* context = mActiveContext;
    if (!context)
        return nullptr;

    return context->getCurrentEvent();
}

Event* Manager::getActiveEventForEventSystem() const {
    Context* context = mActiveContext;
    if (!context)
        return nullptr;

    return context->getCurrentEvent();
}

void Manager::incrementAliveEventFlowCount() {
    mAliveEventFlowCount = sead::Mathi::min(mAliveEventFlowCount + 1, 0x100);
}

act::BaseProcLink* Manager::getBaseProcLinkFromActiveEvent(const sead::SafeString& actor_name,
                                                           const sead::SafeString& instance_name) {
    Context* context = mActiveContext;
    if (!context)
        return nullptr;

    Actor* actor = context->getActorByName(actor_name, instance_name);
    if (!actor)
        return nullptr;

    return &actor->getProcLink();
}

void Manager::setNoDeleteCurrentActor(bool no_delete) {
    if (mActiveContext)
        mActiveContext->setNoDeleteCurrentActor(no_delete);
}

bool Manager::getActiveEventName(const char** name, const char** entry_point, act::Actor*) {
    if (!mActiveContext)
        return false;

    if (name)
        *name = mActiveContext->getEventName().cstr();
    if (entry_point)
        *entry_point = mActiveContext->getEntryPointName().cstr();

    return true;
}

// NON_MATCHING: the compiler evaluates the two inlined string comparisons in a different order
// and assigns the temporaries to different registers; the logic is identical.
bool Manager::isActiveEventNameEqualTo(const sead::SafeString& event_name,
                                       const sead::SafeString& entry_point) const {
    Context* context = mActiveContext;
    if (!context)
        return false;

    const Metadata& metadata = context->getBaseProcLinkForEvent()->getMetadata();
    if (event_name != metadata.getEventName())
        return false;

    if (!entry_point.isEmpty() && entry_point != metadata.getEntryPointName())
        return false;

    return true;
}

bool Manager::isActiveEventNameEqualTo(const BaseProcLinkForEvent* link) const {
    const Metadata& metadata = link->getMetadata();
    return isActiveEventNameEqualTo(metadata.getEventName().cstr(),
                                    metadata.getEntryPointName().cstr());
}

act::BaseProcLink* Manager::getBaseProcLinkForActorOrActiveLink(act::Actor* actor) {
    if (actor) {
        for (s32 i = 0; i < 0x20; ++i) {
            if (mContexts[i] && mContexts[i]->getActorByPointer(actor))
                return &mContexts[i]->getBaseProcLinkForEvent()->mLink;
        }
    }

    Context* context = mActiveContext;
    return context ? &context->getBaseProcLinkForEvent()->mLink : nullptr;
}

// NON_MATCHING: the compiler keeps the resolved context in a callee-saved register across the
// dynamic cast, so the stack frame is slightly different; the logic is identical.
act::Actor* Manager::getStarterActor(act::Actor* actor) {
    Context* context = nullptr;
    if (actor) {
        for (s32 i = 0; i < 0x20; ++i) {
            Context* c = mContexts[i];
            if (c && c->getActorByPointer(actor)) {
                context = c;
                break;
            }
        }
    }

    if (!context) {
        if (!mActiveContext)
            return nullptr;
        context = mActiveContext;
    }

    act::BaseProc* proc = context->getBaseProcLinkForEvent()->mLink.getProc(nullptr, nullptr);
    return sead::DynamicCast<act::Actor>(proc);
}

// NON_MATCHING: the inlined string comparison blocks are laid out with different register
// assignments; the logic is identical.
bool Manager::checkActiveContextEventName(const sead::SafeString& event_name,
                                          const sead::SafeString& entry_point) {
    Context* context = mActiveContext;
    if (!context)
        return false;

    const Metadata& metadata = context->getBaseProcLinkForEvent()->getMetadata();
    if (metadata.getEventName() != event_name)
        return false;
    if (metadata.getEntryPointName() != entry_point)
        return false;

    return true;
}

// NON_MATCHING: the inlined string copy repeats the source string's termination check and scans
// the string with a different stride; the logic is identical.
bool Manager::getEventEntryPointName(sead::BufferedSafeString* out) {
    Context* context = mActiveContext;
    if (!context)
        return false;

    const sead::SafeString& entry_point =
        context->getBaseProcLinkForEvent()->getMetadata().getEntryPointName();
    out->copy(entry_point);
    return true;
}

bool Manager::checkEventCancel() {
    Context* context = mActiveContext;
    if (!context)
        return false;

    Event* event = context->getCurrentEventUnchecked();
    return event->hasFlag(Event::Flag::CancelRequested);
}

bool Manager::isEventStartableAir(const BaseProcLinkForEvent* link) {
    if (link->getMetadata().getFlags().getDirect() != cEachFrameFlags) {
        if (!link->getMetadata().isSkipIsStartableAirCheck()) {
            al::ByamlIter iter;
            InfoData* info = InfoData::instance();
            if (info->getEntry(&iter, sead::SafeString(link->getMetadata().getEventName().cstr()),
                               sead::SafeString(link->getMetadata().getEntryPointName().cstr()))) {
                bool is_startable_air = false;
                iter.tryGetBoolByKey(&is_startable_air, "is_startable_air");
                if (!is_startable_air) {
                    // The event is not marked as startable in the air, so it may only start while
                    // the player is on ground.
                    act::PlayerLink* player_link = mPlayerLink;
                    if (player_link && !player_link->isGroundForEvent())
                        return false;
                }
            }
        }
    }

    return true;
}

bool Manager::isEventStartableAirFlag(const BaseProcLinkForEvent* link) {
    bool is_startable_air = false;

    if (link->getMetadata().getFlags().getDirect() != cEachFrameFlags) {
        if (!link->getMetadata().isSkipIsStartableAirCheck()) {
            al::ByamlIter iter;
            InfoData* info = InfoData::instance();
            sead::SafeString event_name = link->getMetadata().getEventName().cstr();
            sead::SafeString entry_point = link->getMetadata().getEntryPointName().cstr();
            if (info->getEntry(&iter, event_name, entry_point))
                iter.tryGetBoolByKey(&is_startable_air, "is_startable_air");
        }
    }

    return is_startable_air;
}

// NON_MATCHING: the inlined pending-event destruction loop schedules the node and link pointer
// adjustments differently; the logic is identical.
void Manager::clearAllPendingEvents() {
    for (Context*& context : mContexts) {
        if (context)
            context->startEventFlow(false);
    }

    mPendingEventsLock.lock();
    mPendingEvents.clear();
    mPendingEventsLock.unlock();

    _1d12c = true;
}

bool Manager::finishedLoadingResidentData() {
    bool actors = mEventSysActors->finishedLoading();
    mEventFlowMgr->calc(true);
    return actors & mEventFlowMgr->areAllEventFlowsReady();
}

// NON_MATCHING: the context loop's bound is tested with an inclusive upper bound instead of an
// exclusive one; the logic is identical.
bool Manager::eventResidentMgrFinished() {
    bool ok = true;
    for (Context* context : mContexts) {
        if (context)
            ok = ok & context->loadEventResources(false);
    }

    bool loaded = mEventFlowMgr->loadEventResourceForAllEventFlows(false);
    if (!(ok & loaded))
        return false;

    for (s32 i = 0; i < 0x20; i += 2) {
        if (mContexts[i] || mContexts[i + 1])
            return false;
    }

    return mEventFlowMgr->areAllEventFlowsUnloaded();
}

void Manager::loadResidentEvents(sead::Heap* heap) {
    res::LoadRequest request;
    request.mRequester = "EventManager";
    request.mLoadCompressed = false;

    res::Handle handle;
    handle.load("Event/ResidentEvent.byml", &request, nullptr);

    auto* resource = sead::DynamicCast<sead::DirectResource>(handle.getResource());
    al::ByamlIter root(resource->getRawData());

    for (s32 i = 0; i < root.getSize(); ++i) {
        al::ByamlIter iter;
        if (!root.tryGetIterByIndex(&iter, i))
            continue;

        const char* file = nullptr;
        const char* entry = nullptr;
        iter.tryGetStringByKey(&file, "file");
        iter.tryGetStringByKey(&entry, "entry");

        mEventFlowMgr->load(file, entry, true, true, nullptr);
    }

    mEventSysActors->loadEventSystemActors(heap);
}

bool Manager::callEvent(const Metadata& metadata, act::Actor* actor, void* user_data) {
    if (actor) {
        if (actor->getState() == act::BaseProc::State::Delete)
            return false;
        if (actor->isDeleteRequested())
            return false;
    }

    CallArg arg;
    arg.mUserData = user_data;
    arg.mActor = actor;
    arg.mMetadata = &metadata;

    int out = 0x1ff;
    if (!doCallEvent(arg, &out))
        return false;

    if (out != cEachFrameFlags)
        mFlags |= 0x100;

    return true;
}

bool Manager::callEvent(CallArg* arg) {
    int out = 0x1ff;
    if (!doCallEvent(*arg, &out))
        return false;

    if (out != cEachFrameFlags)
        mFlags |= 0x100;

    return true;
}

bool Manager::callEventMaybe(const Metadata& metadata, act::Actor* actor) {
    return false;
}

bool Manager::handleEventMessage(const ksys::Message* message) {
    if (!message)
        return true;

    // Only the messages that the resident events send to the manager are handled here.
    if (message->getType().value - 0x800001U > 1U)
        return true;

    if (!message->getUserData())
        return true;

    auto* link = static_cast<BaseProcLinkForEvent*>(message->getUserData());
    if (!link)
        return true;

    act::Actor* actor = link->acquireActor();
    if (actor) {
        if (actor->getState() == act::BaseProc::State::Delete)
            return true;
        if (actor->isDeleteRequested())
            return true;
    }

    CallArg arg;
    arg.mUserData = nullptr;
    arg.mActor = actor;
    arg.mMetadata = &link->getMetadata();

    int out = 0x1ff;
    if (doCallEvent(arg, &out)) {
        if (out != cEachFrameFlags)
            mFlags |= 0x100;
        link->reset();
    }

    return true;
}

// NON_MATCHING: the compiler lays the blocks out in the opposite order and merges the two
// entry-point validation checks, making the function a little smaller; the logic is identical.
bool Manager::doCallEvent(const CallArg& arg, int* out) {
    BaseProcLinkForEvent link(arg);

    const Metadata* metadata = arg.mMetadata;
    if (metadata) {
        if (!metadata->getEventName().startsWith("Demo") && metadata->getEntryPointName().isEmpty())
            return false;
    }

    bool matched = false;
    if (mSceneChangeEventFlowName.isEmpty()) {
        if (mFlags & 0x20000)
            return false;
        if (link.mIsSkipStartInterval)
            return false;
        if (mIsResetting)
            return false;
    } else {
        if (mSceneChangeEventFlowName != metadata->getEventName())
            return false;
        mSceneChangeEventFlowName.clear();
        matched = true;
    }

    mPendingEventsLock.lock();

    if (!matched && !mActorFactory->canStartEventEvenInAir(&link)) {
        mPendingEventsLock.unlock();
        return false;
    }

    if (!matched && !isEventStartableAir(&link)) {
        mPendingEventsLock.unlock();
        return false;
    }

    const int flags = link.getMetadata().getFlags().getDirect();
    if (flags != cEachFrameFlags) {
        if (!matched && mActiveContext) {
            mPendingEventsLock.unlock();
            return false;
        }

        // Collect the pending events that the new event should replace.
        BaseProcLinkForEvent* to_remove[0x80];
        s32 num_to_remove = 0;
        for (BaseProcLinkForEvent& pending : mPendingEvents) {
            const int pending_flags = pending.getMetadata().getFlags().getDirect();
            if (matched) {
                if (pending_flags != cEachFrameFlags && pending_flags > flags) {
                    to_remove[num_to_remove < 0x80 ? num_to_remove : 0] = &pending;
                    ++num_to_remove;
                }
            } else if (pending_flags != cEachFrameFlags) {
                if (pending_flags <= flags) {
                    mPendingEventsLock.unlock();
                    return false;
                }
                to_remove[num_to_remove < 0x80 ? num_to_remove : 0] = &pending;
                ++num_to_remove;
            }
        }

        for (s32 i = 0; i < num_to_remove; ++i)
            mPendingEvents.erase(to_remove[i < 0x80 ? i : 0]);
    }

    bool success = mPendingEvents.emplaceBack(arg) != nullptr;

    if (out)
        *out = flags;

    mPendingEventsLock.unlock();
    return success;
}

Manager::~Manager() {
    if (mEventHeap)
        mEventHeap->destroy();
    mEventHeap = nullptr;
}

// NON_MATCHING: the compiler schedules the inlined string comparisons and the register allocation
// differently (the actor and context temporaries end up in different registers), and it uses a byte
// load for the ride state instead of a masked word load; the logic is identical.
bool Manager::someWeirdHardcodedCheck_KorokOrGanonOrBowling(act::Actor* actor) {
    Context* context = mActiveContext;
    if (!context)
        return false;

    Event* event = context->getCurrentEvent();
    if (!event)
        return false;

    if (event->getEntryPointName() == "RollResult_Npc_Bowling_StepStart")
        return false;

    if (actor->checkFlag(act::Actor::ActorFlag::IsExcludedFromEvents))
        return false;

    if (!event->byte3FlagIsSet())
        return false;

    if (mActiveContext) {
        if (mActiveContext->getBaseProcLinkForEvent()->mLink.hasProcById(actor))
            return false;

        map::Object* obj = actor->getMapObject();
        if (obj && obj->getLinkData()) {
            map::ObjectLink* link =
                obj->getLinkData()->mLinksToSelf.findLinkWithType(map::MapLinkDefType::DemoMember);
            if (link) {
                act::ActorLinkConstDataAccess accessor;
                act::acquireActor(&mActiveContext->getBaseProcLinkForEvent()->mLink, &accessor);
                if (accessor.getMapObject() == link->other_obj)
                    return false;
            }
        }
    }

    if (!mActiveContext2 && mAliveEventFlowCount > 0) {
        if (actor->getAiInhibitor())
            return false;

        map::Object* obj = actor->getMapObject();
        if (!obj)
            return true;

        return !obj->getFlags0().isOn(map::Object::Flag0::IsRegistered);
    }

    if (!actor->getMapObject()) {
        sead::SafeString name = actor->getName();
        act::getSameGroupActorName(&name, actor);
        if (name == "Animal_Sunazarashi_A")
            return true;

        if (!actor->getMapObject())
            return false;
    }

    if (actor->getName() == "Enemy_Dragon")
        return false;

    if (uking::act::Rideable* rideable = actor->getRideable()) {
        if ((rideable->getProcLink().mRideState & 0xff) == 1)
            return false;
    }

    if (actor->getActorFlags2().isOn(act::Actor::ActorFlag2::HasConnectedCalcParent)) {
        act::BaseProc* parent = actor->getConnectedCalcParent();
        if (sead::IsDerivedFrom<act::Actor>(parent) &&
            act::isPlayerProfile(static_cast<act::Actor*>(parent)))
            return false;
    }

    if (checkActiveContextEventName("Demo017_0", "HiddenKorok_Ground") ||
        checkActiveContextEventName("Demo017_0", "HiddenKorok_Air")) {
        if (actor->getName() == "FldObj_KorokStoneLift_A_01")
            return false;
        if (actor->getName() == "KorokAnswerResponce")
            return false;
        if (actor->getName() == "LinkTagOr")
            return false;
        if (actor->getName() == "SwitchTimeLag")
            return false;
        if (actor->getName() == "Obj_LiftRockWhite_A_01")
            return false;
        if (actor->getName() == "Obj_LiftRockEldin_A_01")
            return false;
        if (actor->getName() == "Obj_LiftRockGerudo_A_01")
            return false;
        if (actor->getName() == "FldObj_PushRock_Korok")
            return false;
    }

    if (checkActiveContextEventName("Demo717_0", "Demo717_0") ||
        checkActiveContextEventName("Demo717_0", "Demo717_0_Down") ||
        checkActiveContextEventName("Demo717_0", "Demo717_0_OnWall") ||
        checkActiveContextEventName("HyruleCastle", "GanonDead")) {
        if (actor->getName() == "Enemy_Ganon")
            return false;
    }

    return true;
}

// NON_MATCHING: the compiler strength-reduces the child-count comparison and schedules the
// increment and the clamped array index calculation in a different order; the logic is identical.
void Manager::loadSceneChangeEventFlow(const sead::SafeString& flow_name,
                                       const sead::SafeString& entry_point) {
    if (flow_name.isEmpty())
        return;

    mSceneChangeEventFlowName.copy(flow_name);
    mSceneChangeEventFlows[0] = mEventFlowMgr->load(flow_name, entry_point, false, false, nullptr);

    al::ByamlIter iter;
    if (!InfoData::instance()->getEntry(&iter, flow_name, entry_point))
        return;

    al::ByamlIter child;
    if (!iter.tryGetIterByKey(&child, "child"))
        return;

    s32 count = 1;
    for (s32 i = 0; i < child.getSize(); ++i) {
        al::ByamlIter elem;
        if (!child.tryGetIterByIndex(&elem, i))
            continue;

        if (count > 1)
            return;

        const char* file;
        const char* entry;
        if (!elem.tryGetStringByKey(&file, "file"))
            continue;
        if (!elem.tryGetStringByKey(&entry, "entry"))
            continue;

        mSceneChangeEventFlows[count] = mEventFlowMgr->load(file, entry, false, false, nullptr);
        ++count;
    }
}

void Manager::setActorBeingDeletedOnContexts(act::Actor* actor) {
    for (Context* context : mContexts) {
        if (!context)
            continue;
        if (mActiveContext == context)
            continue;
        if (!context->getBaseProcLinkForEvent()->mLink.hasProcById(actor))
            continue;

        context->setActorBeingDeleted();
    }
}

}  // namespace ksys::evt
